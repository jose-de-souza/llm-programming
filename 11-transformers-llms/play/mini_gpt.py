#!/usr/bin/env python3
"""A GPT you can train on your laptop tonight and talk to afterwards.

This is a real decoder-only transformer — the architecture of "Attention Is
All You Need" (2017) as used by GPT-2 (2019) — at a scale a laptop CPU can
train: ~0.8M parameters, character-level, learning from 1 MB of Shakespeare.
GPT-2 differs from this file mainly by being bigger (1.5B parameters, better
tokenizer, more data); the code shape is the same.

    pip install torch                      # CPU build is fine
    python3 mini_gpt.py train              # ~30-60 min on a laptop CPU;
                                           #   Ctrl+C anytime, it checkpoints
    python3 mini_gpt.py train --steps 500  # a 5-minute taste (crude output)
    python3 mini_gpt.py chat               # talk to what you trained

'chat' here means: you type, the model continues the text in its only voice
— Elizabethan drama. Instruction-following chat (ChatGPT, Claude) is this
exact machinery plus RLHF (see the InstructGPT paper in ../ouyang/).
"""

import argparse
import math
import os
import urllib.request

import torch
import torch.nn as nn
import torch.nn.functional as F

# ----------------------------------------------------------------- config
BLOCK = 128      # context window: how many characters the model can see back
N_EMBD = 128     # width of every token's vector
N_HEAD = 4       # parallel attention heads
N_LAYER = 4      # stacked transformer blocks
DATA_URL = ("https://raw.githubusercontent.com/karpathy/char-rnn/master/"
            "data/tinyshakespeare/input.txt")
DATA_FILE = os.path.join(os.path.dirname(__file__), "shakespeare.txt")


def ckpt_path(data_file):
    """One checkpoint per corpus, so Shakespeare and TinyStories
    don't overwrite each other."""
    stem = os.path.splitext(os.path.basename(data_file))[0]
    suffix = "" if stem == "shakespeare" else "-" + stem
    return os.path.join(os.path.dirname(__file__),
                        f"mini_gpt{suffix}.pt")


class SelfAttention(nn.Module):
    """The 2017 idea: every position looks at every earlier position and
    decides, with learned weights, what is relevant to predicting next."""

    def __init__(self):
        super().__init__()
        self.qkv = nn.Linear(N_EMBD, 3 * N_EMBD)
        self.proj = nn.Linear(N_EMBD, N_EMBD)
        mask = torch.tril(torch.ones(BLOCK, BLOCK))     # no peeking ahead
        self.register_buffer("mask", mask.view(1, 1, BLOCK, BLOCK))

    def forward(self, x):
        B, T, C = x.shape
        q, k, v = self.qkv(x).split(N_EMBD, dim=2)
        # reshape into heads: (B, heads, T, head_size)
        q = q.view(B, T, N_HEAD, C // N_HEAD).transpose(1, 2)
        k = k.view(B, T, N_HEAD, C // N_HEAD).transpose(1, 2)
        v = v.view(B, T, N_HEAD, C // N_HEAD).transpose(1, 2)
        att = (q @ k.transpose(-2, -1)) / math.sqrt(k.size(-1))  # similarity
        att = att.masked_fill(self.mask[:, :, :T, :T] == 0, float("-inf"))
        att = F.softmax(att, dim=-1)        # attention weights sum to 1
        out = att @ v                       # weighted mix of past values
        out = out.transpose(1, 2).contiguous().view(B, T, C)
        return self.proj(out)


class Block(nn.Module):
    """Attention (talk to the past) + MLP (think it over), with residuals."""

    def __init__(self):
        super().__init__()
        self.ln1 = nn.LayerNorm(N_EMBD)
        self.attn = SelfAttention()
        self.ln2 = nn.LayerNorm(N_EMBD)
        self.mlp = nn.Sequential(
            nn.Linear(N_EMBD, 4 * N_EMBD), nn.GELU(),
            nn.Linear(4 * N_EMBD, N_EMBD),
        )

    def forward(self, x):
        x = x + self.attn(self.ln1(x))
        x = x + self.mlp(self.ln2(x))
        return x


class MiniGPT(nn.Module):
    def __init__(self, vocab_size):
        super().__init__()
        self.tok_emb = nn.Embedding(vocab_size, N_EMBD)   # what a char is
        self.pos_emb = nn.Embedding(BLOCK, N_EMBD)        # where it sits
        self.blocks = nn.Sequential(*[Block() for _ in range(N_LAYER)])
        self.ln = nn.LayerNorm(N_EMBD)
        self.head = nn.Linear(N_EMBD, vocab_size)         # scores for next char

    def forward(self, idx):
        B, T = idx.shape
        pos = torch.arange(T, device=idx.device)
        x = self.tok_emb(idx) + self.pos_emb(pos)
        x = self.blocks(x)
        return self.head(self.ln(x))

    @torch.no_grad()
    def generate(self, idx, n_new, temperature=0.8):
        for _ in range(n_new):
            logits = self(idx[:, -BLOCK:])[:, -1, :] / temperature
            probs = F.softmax(logits, dim=-1)
            idx = torch.cat([idx, torch.multinomial(probs, 1)], dim=1)
            yield idx[0, -1].item()


# ----------------------------------------------------------------- data
def load_data(data_file):
    if not os.path.exists(data_file):
        if data_file != DATA_FILE:
            raise SystemExit(f"corpus not found: {data_file}")
        print(f"downloading tiny shakespeare (~1 MB) from\n  {DATA_URL}")
        urllib.request.urlretrieve(DATA_URL, data_file)
    with open(data_file, encoding="utf-8") as f:
        text = f.read()
    chars = sorted(set(text))
    stoi = {c: i for i, c in enumerate(chars)}
    data = torch.tensor([stoi[c] for c in text], dtype=torch.long)
    return data, chars


def get_batch(data, batch_size=32):
    ix = torch.randint(len(data) - BLOCK - 1, (batch_size,))
    x = torch.stack([data[i:i + BLOCK] for i in ix])
    y = torch.stack([data[i + 1:i + BLOCK + 1] for i in ix])  # shifted by 1:
    return x, y               # the training signal is just "the next char"


# ----------------------------------------------------------------- modes
def train(steps, data_file):
    data, chars = load_data(data_file)
    CKPT = ckpt_path(data_file)
    model = MiniGPT(len(chars))
    start = 0
    if os.path.exists(CKPT):
        ckpt = torch.load(CKPT, map_location="cpu")
        try:
            model.load_state_dict(ckpt["model"])
        except RuntimeError:
            raise SystemExit(
                f"{CKPT} was trained with a different architecture "
                f"(did you change N_LAYER/N_EMBD/BLOCK?). Delete it "
                f"to start fresh.")
        start = ckpt["step"]
        print(f"resuming from step {start}")
    n_params = sum(p.numel() for p in model.parameters())
    print(f"model: {n_params/1e6:.2f}M parameters "
          f"(GPT-2 was {1558:.0f}M — same architecture)")
    opt = torch.optim.AdamW(model.parameters(), lr=3e-4)

    step = start - 1   # so an immediate interrupt still saves sanely
    try:
        for step in range(start, start + steps):
            x, y = get_batch(data)
            logits = model(x)
            loss = F.cross_entropy(logits.view(-1, logits.size(-1)), y.view(-1))
            opt.zero_grad()
            loss.backward()
            opt.step()
            if step % 50 == 0:
                print(f"step {step:5}  loss {loss.item():.3f}   "
                      f"(random guessing would be {math.log(len(chars)):.2f})")
    except KeyboardInterrupt:
        print("\ninterrupted — saving checkpoint")
    torch.save({"model": model.state_dict(), "step": step + 1,
                "chars": chars}, CKPT)
    print(f"saved {CKPT} at step {step + 1}. Run: python3 mini_gpt.py chat")


def chat(data_file):
    CKPT = ckpt_path(data_file)
    if not os.path.exists(CKPT):
        print(f"no checkpoint at {CKPT} — run "
              f"'python3 mini_gpt.py train' (same --data) first")
        return
    ckpt = torch.load(CKPT, map_location="cpu")
    chars = ckpt["chars"]
    stoi = {c: i for i, c in enumerate(chars)}
    model = MiniGPT(len(chars))
    model.load_state_dict(ckpt["model"])
    model.eval()
    print(f"mini-gpt at training step {ckpt['step']}. Type something (a name,")
    print("a line of dialogue); the model continues it. Empty line to quit.")
    while True:
        try:
            prompt = input("\nyou> ")
        except EOFError:
            break
        if not prompt.strip():
            break
        prompt = prompt + "\n"
        idx = torch.tensor([[stoi.get(c, 0) for c in prompt]])
        print("gpt> ", end="", flush=True)
        for token in model.generate(idx, n_new=300):
            print(chars[token], end="", flush=True)
        print()


if __name__ == "__main__":
    ap = argparse.ArgumentParser()
    ap.add_argument("mode", choices=["train", "chat"])
    ap.add_argument("--steps", type=int, default=3000)
    ap.add_argument("--data", default=DATA_FILE,
                    help="text corpus to train on (default: Shakespeare; "
                         "try tinystories.txt — see the README)")
    args = ap.parse_args()
    (train(args.steps, args.data) if args.mode == "train"
     else chat(args.data))
