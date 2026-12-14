[Index](../README.md) | Previous: [08 Neural Networks](../08-deep-learning/README.md)

# Chapter 9 — Predict the next word

The whole chain converges here. Shannon modelled language as probability
(1948, chapter 4); Bengio made the model neural (2003); and in 2017 eight
people at Google replaced recurrence with **attention** — every word
directly consults every earlier word — in "Attention Is All You Need."
The transformer trains in parallel on GPU farms (chapter 3's curve),
eats the crawled web (chapter 6), and scales *predictably*: the scaling
laws (2020) showed loss falls as a clean power law in compute, data and
parameters. GPT-3 (2020) showed that at sufficient scale, next-word
prediction yields translation, arithmetic, and code **nobody trained it
for**. The last step from autocomplete to assistant is RLHF (InstructGPT,
2022): humans rank outputs, a reward model learns the ranking, the LLM is
tuned against it. That recipe is ChatGPT, Claude, Gemini.

The punchline of the whole repository: an LLM is not "coded." The code —
this chapter's `mini_gpt.py`, essentially — is a few hundred lines. The
*behavior* lives in billions of learned weights: a program (chapter 5)
that was trained (chapter 7), not written. Lovelace's 1843 "the Engine
might compose elaborate pieces of music" took 180 years to compile.

## Play — train a GPT tonight, chat with it tomorrow

```bash
pip install torch
python3 play/mini_gpt.py train               # ~30-60 min on a laptop CPU
python3 play/mini_gpt.py train --steps 500   # or a 5-minute taste
python3 play/mini_gpt.py chat                # talk to what you made
```

`mini_gpt.py` is a genuine decoder-only transformer — the GPT-2
architecture at 1/2000th scale (0.83M parameters, character-level) —
training on 1 MB of Shakespeare. Training is interruptible (Ctrl+C) and
resumable; loss prints against the "random guessing" baseline so you can
see learning happen in the first minute.

What to expect, honestly: at step 500 it produces word-shaped gibberish;
at step 3000, spelled words and stage directions (`KING HENRY:`); at
10000, grammatical pseudo-Shakespeare. "Chat" means it continues your
text in its only register — Elizabethan drama. It will not answer
questions: it is GPT without the RLHF step, which is precisely the
lesson. Read the InstructGPT paper in [ouyang/](ouyang/) to see what
turns this into an assistant.

Things to try:

- Watch attention earn its keep: set `N_LAYER = 1` and compare loss curves.
- Replace `shakespeare.txt` with your own corpus — song lyrics, your code,
  Portuguese prose. It learns whatever distribution you feed it.
- Read `SelfAttention.forward`: 15 lines. That's the mechanism behind the
  model you're talking to right now.
- Then do the full version: Karpathy's
  [*Let's build GPT*](https://www.youtube.com/@AndrejKarpathy) builds this
  same file live, and [nanoGPT](https://github.com/karpathy/nanoGPT)
  reproduces actual GPT-2 if you have the GPUs.

### Want a real conversation locally?

Skip the training and run someone else's weights: `ollama` or Hugging
Face's `transformers` will run small open models (Qwen, Llama, Gemma
classes) on a laptop. Instructive in a different way: you'll feel the gap
between 0.8M and 8B parameters.

## The groundbreaking works (all in this directory)

- **Vaswani et al. (2017), "Attention Is All You Need"** —
  [vaswani/vaswani-2017-attention-is-all-you-need.pdf](vaswani/vaswani-2017-attention-is-all-you-need.pdf)
- **Bahdanau, Cho & Bengio (2014)** — attention's debut, in translation —
  [bahdanau/bahdanau-2014-neural-mt-attention.pdf](bahdanau/bahdanau-2014-neural-mt-attention.pdf)
- **Devlin et al. (2018), BERT** — pretrain-then-finetune becomes the
  standard — [devlin/devlin-2018-bert.pdf](devlin/devlin-2018-bert.pdf)
- **Radford et al. (2019), GPT-2** —
  [radford/radford-2019-gpt2-language-models.pdf](radford/radford-2019-gpt2-language-models.pdf)
- **Brown et al. (2020), GPT-3** — in-context learning —
  [brown/brown-2020-gpt3-few-shot-learners.pdf](brown/brown-2020-gpt3-few-shot-learners.pdf)
- **Kaplan et al. (2020), scaling laws** —
  [kaplan/kaplan-2020-scaling-laws.pdf](kaplan/kaplan-2020-scaling-laws.pdf)
  and **Hoffmann et al. (2022), Chinchilla** —
  [hoffmann/hoffmann-2022-chinchilla-compute-optimal.pdf](hoffmann/hoffmann-2022-chinchilla-compute-optimal.pdf)
- **Ouyang et al. (2022), InstructGPT / RLHF** —
  [ouyang/ouyang-2022-instructgpt-rlhf.pdf](ouyang/ouyang-2022-instructgpt-rlhf.pdf)

Suggested order: Vaswani → GPT-2 → GPT-3 (skim) → InstructGPT → scaling
laws. Read Bahdanau and BERT when you want the connective tissue.

## Going deeper

- 🎬 [Karpathy](https://www.youtube.com/@AndrejKarpathy) — *Let's build
  GPT* and *Deep Dive into LLMs*; nothing better exists.
- 🎬 3Blue1Brown — the [transformer chapters](https://www.3blue1brown.com/topics/neural-networks).
- 🌐 Alammar, [*The Illustrated Transformer*](https://jalammar.github.io/illustrated-transformer/)
  and [*Illustrated GPT-2*](https://jalammar.github.io/illustrated-gpt2/).
- 🌐 [Hugging Face course](https://huggingface.co/learn) — free, hands-on.
- 🌐 [Lilian Weng's blog](https://lilianweng.github.io/) — survey depth.
- 💰 Raschka, *Build a Large Language Model (From Scratch)* (Manning) —
  this chapter, book length.
- 💰 Alammar & Grootendorst, *Hands-On Large Language Models* (O'Reilly).

**The end of the chain** — which is really a loop: LLMs now write code
(chapter 5), design chips (chapter 3), and do mathematics (chapter 1).
Boole called his book *The Laws of Thought*; the question of whether this
is that is yours to take from here.
