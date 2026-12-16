"""make_assistant.py — train your OWN assistant, for real.

The industry's open secret, stated plainly in this chapter's README:
nobody trains from scratch twice. The pretraining run (megawatts,
months) produces a BASE model that merely continues text; the
assistant is then MADE from it with comparatively tiny training —
and that second training fits on your machine. This script is that
second training: InstructGPT's step 1 (fine-tune on demonstrations),
on your laptop, on weights you keep.

    pip install torch transformers datasets peft

    python3 make_assistant.py train                # ~1-3 h on CPU
    python3 make_assistant.py train --steps 100    # 15-min taste
    python3 make_assistant.py chat                 # talk to YOURS
    python3 make_assistant.py chat --base          # the before-photo

What you should observe, and why it is the whole lesson:

  chat --base   the raw base model CONTINUES your words — ask it a
                question and it may answer, ask three more questions,
                or drift into a forum post. It is an autocomplete.
  chat          after your fine-tune, the SAME weights (~98.6% of
                them untouched) answer in user/assistant turns. You did
                that, with ~2000 examples and one training loop.

The loop below is the only loop this course has taught since chapter
10 — forward, loss, backward, nudge — written with PyTorch doing the
backward pass you hand-checked in chatbot_v3.c.

LoRA, the one new trick: the base model's matrices are frozen, and
each gets a small low-rank patch (a few thousand numbers) that IS
trained. You train ~1.4% of the weights (1.84M of 135M — the script
prints the exact figure), which is why this fits in laptop memory. (Same idea the industry uses to customize models
cheaply.)
"""

import argparse
import os
import sys

import torch

torch.set_num_threads(os.cpu_count() or 1)  # use every core you own
from torch.utils.data import DataLoader
from transformers import AutoModelForCausalLM, AutoTokenizer

BASE = "HuggingFaceTB/SmolLM2-135M"  # a real pretrained base model:
#   135M parameters, trained by Hugging Face on ~2T tokens — the
#   pretraining you are NOT paying for. Swap for SmolLM2-360M (or
#   -1.7B with a GPU) and everything below still works, just better.
# anchor to this file's directory, so it works from anywhere
# (the README says `python3 play/make_assistant.py ...` from the
# chapter folder — a CWD-relative path would miss the adapter)
ADAPTER_DIR = os.path.join(os.path.dirname(os.path.abspath(__file__)),
                           "assistant-lora")
MAXLEN = 256


def fmt(instruction, response=None):
    """One fixed conversation format. The fine-tune's entire job is
    to burn this shape into the model: User asks, Assistant answers,
    then STOPS (the eos token is part of the lesson)."""
    text = f"User: {instruction.strip()}\nAssistant:"
    if response is not None:
        text += f" {response.strip()}"
    return text


def load_examples(tok, maxlen, n=2000):
    """Dolly-15k: 15,000 instruction->response pairs written by
    (consenting, paid) humans at Databricks in 2023 — a tiny public
    cousin of InstructGPT's step-1 demonstrations. Examples are kept
    only if they FIT in maxlen tokens: a truncated example loses its
    end-of-text token, which would quietly un-teach "stop when you
    have answered"."""
    from datasets import load_dataset

    max_chars = maxlen * 6  # cheap pre-filter; the real check is below
    ds = load_dataset("databricks/databricks-dolly-15k", split="train")
    ds = ds.filter(lambda r: r["context"] == "" and
                   len(r["instruction"]) + len(r["response"]) < max_chars)
    ds = ds.shuffle(seed=1)
    kept = []
    for r in ds:
        text = fmt(r["instruction"], r["response"])
        # the REAL fit test, in tokens, scaffold included: a truncated
        # example loses its end-of-text token and quietly un-teaches
        # "stop when you have answered" — so over-length is dropped
        if len(tok.encode(text)) < maxlen:  # < leaves room for eos
            kept.append(text)
        if len(kept) == n:
            break
    return kept


def train(steps, lr, maxlen, batch, resume):
    from peft import LoraConfig, PeftModel, get_peft_model

    tok = AutoTokenizer.from_pretrained(BASE)
    tok.pad_token = tok.eos_token
    model = AutoModelForCausalLM.from_pretrained(BASE)

    if resume and os.path.isdir(ADAPTER_DIR):
        print(f"resuming from the adapter in {ADAPTER_DIR}/")
        model = PeftModel.from_pretrained(model, ADAPTER_DIR,
                                          is_trainable=True)
    else:
        # Freeze the mountain, train the patches.
        lora = LoraConfig(
            r=16, lora_alpha=32, lora_dropout=0.05,
            task_type="CAUSAL_LM",
            target_modules=["q_proj", "k_proj", "v_proj", "o_proj"],
        )
        model = get_peft_model(model, lora)
    model.print_trainable_parameters()  # ~1.4% — read that line twice

    texts = [t + tok.eos_token for t in load_examples(tok, maxlen)]

    def collate(rows):
        enc = tok(rows, truncation=True, max_length=maxlen,
                  padding=True, return_tensors="pt")
        enc["labels"] = enc["input_ids"].clone()
        enc["labels"][enc["attention_mask"] == 0] = -100  # don't
        return enc  # score the padding

    loader = DataLoader(texts, batch_size=batch, shuffle=True,
                        collate_fn=collate)
    opt = torch.optim.AdamW(
        [p for p in model.parameters() if p.requires_grad], lr=lr)

    model.train()
    step = 0
    print(f"fine-tuning {BASE} for {steps} steps "
          f"(Ctrl+C anytime; the adapter saves at the end)")
    try:
        while step < steps:
            for batch in loader:
                loss = model(**batch).loss   # forward + loss
                loss.backward()              # backward (autograd)
                opt.step()                   # nudge
                opt.zero_grad()
                step += 1
                if step % 10 == 0 or step == 1:
                    print(f"  step {step:4d}/{steps}   loss {loss.item():.3f}")
                if step >= steps:
                    break
    except KeyboardInterrupt:
        print("\ninterrupted — saving what you have")
    model.save_pretrained(ADAPTER_DIR)
    print(f"saved your assistant's patch to {ADAPTER_DIR}/ "
          f"(a few MB — the other 135M weights are the base model)")


def chat(use_base):
    tok = AutoTokenizer.from_pretrained(BASE)
    model = AutoModelForCausalLM.from_pretrained(BASE)
    if not use_base:
        from peft import PeftModel
        try:
            model = PeftModel.from_pretrained(model, ADAPTER_DIR)
        except Exception:
            sys.exit(f"no adapter in {ADAPTER_DIR}/ — run "
                     "'make_assistant.py train' first, or use --base")
    model.eval()

    who = "the RAW BASE model (an autocomplete)" if use_base \
        else "YOUR assistant (base + your fine-tune)"
    print(f"Chatting with {who}. Empty line or Ctrl+D quits.\n")
    while True:
        try:
            line = input("you> ").strip()
        except EOFError:
            print()
            break
        if not line:
            break
        prompt = line if use_base else fmt(line)
        ids = tok(prompt, return_tensors="pt")
        out = model.generate(
            **ids, max_new_tokens=120, do_sample=True, top_p=0.9,
            temperature=0.7, pad_token_id=tok.eos_token_id)
        text = tok.decode(out[0][ids["input_ids"].shape[1]:],
                          skip_special_tokens=True)
        # the fine-tuned model learned to stop; the base one won't,
        # so cut it off at the point where it starts a new "User:"
        print("bot>" + text.split("\nUser:")[0].rstrip())


if __name__ == "__main__":
    ap = argparse.ArgumentParser()
    ap.add_argument("mode", choices=["train", "chat"])
    ap.add_argument("--steps", type=int, default=1000)
    ap.add_argument("--lr", type=float, default=2e-4)
    ap.add_argument("--maxlen", type=int, default=MAXLEN,
                    help="truncate examples to this many tokens "
                         "(128 is ~2x faster than 256, slightly "
                         "shorter answers)")
    ap.add_argument("--batch", type=int, default=4)
    ap.add_argument("--base", action="store_true",
                    help="chat with the raw base model (no adapter)")
    ap.add_argument("--resume", action="store_true",
                    help="continue training the saved adapter instead "
                         "of starting a new one")
    args = ap.parse_args()
    if args.mode == "train":
        train(args.steps, args.lr, args.maxlen, args.batch,
              args.resume)
    else:
        chat(args.base)
