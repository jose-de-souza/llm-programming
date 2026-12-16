[Index](../README.md) | Previous: [10 Neural Networks](../10-deep-learning/README.md)

# Chapter 11 — Predict the next word

The whole chain converges here. Shannon modelled language as probability
(1948, chapter 4); Bengio made the model neural (2003); and in 2017 eight
people at Google replaced recurrence with **attention** — every word
directly consults every earlier word — in "Attention Is All You Need."
The transformer trains in parallel on GPU farms (chapter 3's curve),
eats the crawled web (chapter 8), and scales *predictably*: the scaling
laws (2020) showed loss falls as a clean power law in compute, data and
parameters. GPT-3 (2020) showed that at sufficient scale, next-word
prediction yields translation, arithmetic, and code **nobody trained it
for**. The last step from autocomplete to assistant is RLHF (InstructGPT,
2022): humans rank outputs, a reward model learns the ranking, the LLM is
tuned against it. That recipe is ChatGPT, Claude, Gemini.

The punchline of the whole repository: an LLM is not "coded." The code —
this chapter's `mini_gpt.py`, essentially — is a few hundred lines. The
*behavior* lives in billions of learned weights: a program (chapter 5)
that was trained (chapter 9), not written. Lovelace's 1843 prediction
that the Engine "might compose elaborate and scientific pieces of
music" took 180 years to compile.

### The high-school bridge

One piece of school math carries this whole chapter: the **dot
product**. Multiply two lists of numbers position by position and add
it all up — `(1,0)·(1,0) = 1`, `(1,0)·(0,1) = 0`, `(1,0)·(−1,0) = −1`.
Notice what those three answers *mean*: same direction scores high,
unrelated scores zero, opposite scores negative. **A dot product is a
similarity meter.** Chapter 10 turned every word into a list of numbers
(a vector); this chapter's one new trick, attention, is nothing but
dot-product similarity used to decide *which earlier words to listen
to*. If you can multiply and add, you can audit every formula here —
and later in the chapter you will, by pencil.

## The transformer, explained

### The task: predict the next word

Everything rests on one training objective, old enough that Markov
(1913) and Shannon (1948) both played with it: **given the text so far,
predict what comes next.** Take any sentence from the web, hide the
last word, ask the model, compare, compute a loss, backprop, nudge,
next sentence (chapter 10's loop, verbatim). The genius of the choice is
economic: the training data labels itself. No human annotates anything —
every sentence ever written is an exam question with the answer key
attached, so the web (chapter 8) is a billion-exercise textbook that
costs nothing to grade.

Why would that produce intelligence-like behavior? Because predicting
the next word *well* smuggles in everything else. To continue "the
capital of Portugal is" you need geography; to continue "she put the
ice cream in the oven, so when she opened it she found" you need
physics; to continue a half-written Python function you need
programming. A good enough next-word predictor has been forced to
compress the regularities of the world that produced the words. The
open question in 2017 was how far that could go; the answer (below:
scaling laws) turned out to be "further than anyone said out loud."

First, mechanics. Text is chopped into **tokens** — in `mini_gpt.py`
single characters; in production models word-chunks (`transform` +
`er`), a few tens of thousands of distinct ones. Each token is looked
up in a learned table and becomes an **embedding**: a list of a few
hundred numbers that *is* the model's notion of that token. These
coordinates are learned by backprop like every other weight, and
chapter 10's word2vec already showed what such learned coordinates do:
related words drift close together, and directions become meanings
(king − man + woman ≈ queen). The model's output is its next-token
guess — not one word but a **probability for every token in the
vocabulary** (softmax, the same move as chapter 10's letter-reader), so
"The cat sat on the" yields mat 31%, floor 11%, …; generation = sample
a token, append it, predict again — and how boldly to sample is a
dial called **temperature**: chapter 9's weighted die, named at last
(it's the `/ temperature` divisor in `mini_gpt.py`'s `generate`). Every chatbot answer you've ever
read was produced one token at a time by that loop.

### Attention: every word looks at every other word

The hard part of prediction is *context*. In "The keys to the cabinet
**were**/was…", the verb must consult "keys", nine tokens back, and
ignore "cabinet", two back. Pre-2017 models (RNNs, LSTMs — chapter 10's
epilogue) read left to right, squeezing everything seen so far into one
fixed-size running summary: by word 50, word 3 is a rumor. And the
reading was inherently sequential — step 50 needs step 49 — so the
training couldn't use the GPU's real talent, doing a million things at
once.

**Attention** abolishes the running summary: let every token *directly
consult every earlier token*, with learned criteria for whom to listen
to. Each token's embedding is multiplied by three learned weight
matrices to produce three small vectors, best understood as a
database lookup gone soft:

- its **query** — what this token is looking for ("I'm a verb; who's my
  subject?"),
- its **key** — how this token advertises itself ("I'm a plural noun"),
- its **value** — the information it will hand over if chosen.

Each token's query is compared against every earlier token's key — a
dot product, high when they align — and the scores are softmaxed into
weights that sum to 1: *80% of my attention on "keys," 12% on
"cabinet"…* The token then takes the weighted average of the attended
values and folds it into its own representation. "Were/was" has now
effectively *asked who its subject is* and received the answer. No
human defined subjects or verbs: the lookup criteria live in those
three matrices, which backprop sculpts out of random noise because
tokens that consult the right ancestors predict better. (Interpretability
researchers have since opened trained models and found attention heads
doing legible jobs — subject-finding, quote-matching,
previous-occurrence-copying — none of them designed, all of them
emergent. The dozen lines implementing all of this are
`SelfAttention.forward` in `mini_gpt.py` — and the same dozen lines,
with nothing hidden, are the loop marked `ATTENTION` in
`play/chatbot_v3.c`, where Play 1 prints the percentages for a real
sentence.)

One attention row is small enough for a pencil — do it once, in two
dimensions. The current token's query is **q = [1, 0]**: "I'm looking
for something that advertises like [1, 0]." Three earlier tokens
hold keys **k₁ = [1, 0]** (a perfect match), **k₂ = [0, 1]**
(orthogonal — nothing to do with the question), **k₃ = [−1, 0]** (an
anti-match). Dot products, in order: **1, 0, −1**. Divide by √d = √2
to keep scores tame (0.71, 0, −0.71), then softmax: exponentiate
(2.03, 1.00, 0.49) and normalize —

```
attention weights:  0.58   0.28   0.14
```

58% of this token's attention on token 1 — and notice nobody gets
*zero*: softmax de-emphasizes, it never silences, which is why
attention is differentiable and trainable where a hard lookup
wouldn't be. Now each attended token hands over its value — say
v₁ = [2, 0], v₂ = [2, 2], v₃ = [0, 0] — and the output is the
weighted average:

```
0.58·[2,0] + 0.28·[2,2] + 0.14·[0,0] = [1.72, 0.57]
```

Mostly token 1's message, a trace of token 2's, token 3 politely
ignored. That vector is what gets folded into the current token's
representation. Everything learned lives one step earlier: the three
matrices that *manufactured* q, k and v from raw embeddings — those
are the weights backprop sculpts.

The full transformer is this, times everything: ~a hundred attention
heads per layer so each can specialize, alternating with ordinary
chapter-10 layers that digest what attention gathered; repeated for
dozens of layers, so later layers attend over *already-contextualized*
representations — re-description stacked on re-description, chapter 10's
depth story at linguistic scale. And one structural note explains the
"GPT" in the name: the attention is **masked** so each position may
consult only its *past*. That makes every position of every sentence a
simultaneous, independent prediction exercise — a 1000-token document
is 1000 training examples computed **in parallel in one pass**, which
is precisely the all-at-once matrix work GPUs are built for
(chapter 3's curve, cashed in). The architecture isn't smarter than an
LSTM so much as *trainable at a scale an LSTM never could be*. Which
raises the question: what does scale buy?

### Scaling laws: the graph that justified the money

Kaplan et al. (2020) measured it: plot next-word loss against model
size, data size, or compute, on log axes, and you get **straight
lines** across seven orders of magnitude. No plateau, no wall. The loss
of a 10×-bigger model became *calculable in advance* — which converted
"let's try a bigger one" from a hunch into an investment thesis, and is
why the GPT-3 training run (hundreds of GPU-years) was approved at
all. (Hoffmann et al. 2022 corrected the recipe — most models were
oversized and under-fed; data and parameters should grow together —
"Chinchilla," the second-most expensive word in AI.)

The laws predict the *loss*; what nobody predicted is what came with
it. GPT-3 (2020), trained only to continue text, could suddenly be
*instructed in English*: show it two examples of translation in the
prompt and it translates — no retraining, no new weights. The paper's
title names the phenomenon, "few-shot learners," and its quiet
implication is the strangest sentence in this repository: at sufficient
scale, the model doesn't just complete text, it **picks up the pattern
of the prompt and continues it**, as if prompting were programming
(chapter 5's ladder grows a new rung: natural language).

### RLHF: from autocomplete to assistant

One gap remains, and training `mini_gpt.py` will make you feel it
personally. A pure next-word predictor continues; it does not *help*.
Ask it a question and it may answer — or continue with three more
questions, because quizzes are also in the training data. The web
contains manuals and scams, kindness and bile, and the model learned
it **all**, indifferently. Pointing this thing somewhere useful is
called *alignment*, and the 2022 recipe (InstructGPT) does it in three
steps:

1. **Demonstrations.** Hire people to write good answers to real
   prompts; fine-tune the model on them. It now knows the *format* —
   question in, helpful answer out.
2. **A reward model.** Generating good answers is slow for humans, but
   *ranking* two candidate answers is fast. Collect many rankings, then
   train a second network to predict them — a learned taste, chapter
   9's lesson (don't write the rules of "good answer"; learn them from
   examples of preference).
3. **Reinforcement.** Let the language model generate answers, score
   them with the reward model, and nudge the language model's weights
   toward higher scores (reinforcement learning — gradient ascent on
   learned applause).

That pipeline — predict the web, then imitate demonstrations, then
climb a learned reward — is ChatGPT, Claude, Gemini. The base model
knows; RLHF makes it *answer*. It is also where the hard open problems
moved: the model optimizes a learned proxy for human approval, and a
proxy can be gamed — confident-sounding wrongness can out-score honest
uncertainty if raters reward confidence. When a chatbot flatters you or
hallucinates fluently, you are seeing daylight between "what humans
rate highly" and "what is true" — Weizenbaum's ELIZA effect (chapter
9), now industrialized: the readiness to believe anything that talks
is being optimized against, at scale. Every lab's safety team lives in that
gap; the InstructGPT paper (in [ouyang/](ouyang/)) is where to watch it
open.

### How the industry actually trains a GPT

Everything in this repository up to here fits on your laptop. The
last honest thing this course owes you is the gap — what sits between
Play 1's 9,696 parameters and the assistant in your browser.
Structurally, *nothing*: the loop is still forward, loss, backward,
nudge, and the objective is still next-token prediction. The gap is
engineering, and it comes in layers:

- **Data is a factory, not a file.** Crawls of the web (chapter 8's
  machinery, industrialized — Common Crawl alone is petabytes),
  filtered, deduplicated, scored for quality, licensed, mixed to a
  recipe (so much code, so much reference text, so many languages).
  Teams of people do nothing else. The tokenizer is trained first —
  **BPE** greedily merges frequent character pairs until common words
  are one token and rare ones split into parts — fixing the
  vocabulary the model will live with forever.
- **The run is a physical event.** A frontier pretraining run
  occupies tens of thousands of GPUs for months and is measured in
  megawatts and tens of millions of dollars. The model no longer fits
  on one device, so it's sliced three ways at once: different GPUs
  hold different *layers* (pipeline parallel), different *slices of
  each matrix* (tensor parallel), and different *batches of data*
  (data parallel), all synchronizing gradients over a network whose
  bandwidth is as carefully engineered as the math. Arithmetic runs
  in 16-bit floats to double speed and halve memory, with tricks to
  keep training stable; checkpoints are written religiously because
  at that scale hardware *will* fail mid-run. (Our Play 1 needed
  gradient clipping, a learning-rate schedule, weight decay and a
  shuffle just to behave on 45 sentences — the same knobs, at
  industrial size, have teams and dashboards.)
- **The budget is planned on the scaling laws above.** Before
  spending the money, labs read the compute-optimal recipe off the
  Kaplan/Chinchilla curves: this many parameters, this many tokens.
  The loss of the finished model is predicted *before the run
  starts*, and lands.
- **Then the assistant is made, not trained from scratch.** The
  pretrained base model goes through the RLHF pipeline above —
  demonstrations, reward model, reinforcement — plus safety
  evaluations, red-teaming, and serving optimizations (quantization,
  caching, batching) so that inference costs cents, not dollars.

That's the whole gap. Which is why this chapter's second play hands
you the *industry's actual tool* for the job: the same architecture
as Play 1, but written in PyTorch — where `backward()` is one call
because autograd differentiates the graph for you (you hand-checked
chatbot_v3's calculus; PyTorch's is checked the same way, once, for
everyone), and where the same code runs on a GPU by changing one
word. C showed you everything; PyTorch is what you reach for when
you've seen it and now want the furnace.

## Play 1 — chatbot v3: attention, in C you can read (1 minute)

```bash
gcc -Wall -Wextra -O2 -o play/chatbot_v3 play/chatbot_v3.c -lm && ./play/chatbot_v3
```

(Every command in this chapter runs from the chapter folder.)

The chatbot's final form in this course, and the end of its C lineage:
v1 counted pairs (chapter 9), v2 learned word-vectors through a
2-word peephole (chapter 10), v3 is a genuine decoder-only
transformer — token + position embeddings, one attention head,
residuals, an MLP, tied embeddings, trained end to end by
hand-written backprop with Adam, weight decay and gradient clipping.
9,696 parameters — the program counts them at startup — in ~700
lines of libc-and-libm C. Five acts:

0. **It checks its own calculus** — every slope the hand-derived
   backward pass produces is compared against brute force (nudge the
   weight, re-run, measure) before training may start. When it
   prints "the calculus holds," that's not a slogan; it's a test
   that just passed.
1. **Training** — loss falls from the random-guessing baseline; the
   loop is chapter 10's, verbatim.
2. **Watch it attend** — the attention matrix for a real sentence,
   printed as percentages: who consulted whom, decided by three
   matrices backprop sculpted. (At this scale expect pragmatic
   lookups, not grammar professors — but nobody wrote any of it.)
3. **The held-out sentence, one last time** — "i feel glad today"
   is still not in the corpus. v1's counts: 0, mute forever. v3's
   top guess after "i feel glad": **today**, usually at 60-100%
   (the seed is the clock; an occasional run strays lower) — v2's
   embedding transfer is built in (the tied embeddings), and
   attention reads the whole prefix, not a 2-word window. The act
   closes the three-chapter **yardstick**: average surprise on this
   sentence was infinite for v1, ~2.0 for v2, and v3's number prints
   live — hovering around v2's, some runs better, some worse. The
   output says so plainly, because it teaches the right lesson: on
   four words a 2-word window already sees most of what matters;
   attention is paid for *long* dependencies — in act 2's matrix,
   hunt for your run's strongest long-range link, a word consulting
   another four or five back, which no fixed window reaches at any
   training budget.
4. **Talk to it** — and it still learns your lines as you type, now
   by Adam steps.

Things to try:

- Delete the three corpus sentences containing "glad" and watch act
  3 *die*: with no usage evidence at all, the embedding never trains,
  so there is no neighbourhood to transfer through — "today" drops
  out of the top guesses entirely. Transfer needs *evidence of
  usage*, not more epochs (more epochs alone won't kill it: the tied
  embeddings keep "glad" anchored to its three surviving sentences —
  try 1500 epochs and see).
- Recompile with `-DNO_ATTN` (a switch that severs the attention
  path in the forward *and* backward pass, so act 0 still passes)
  and compare: with attention the loss settles near 0.61, without it
  near 0.80 — that gap, measured on your machine, is what the 2017
  paper is worth on 45 sentences. (Don't hand-delete the block
  instead: an edit to the forward pass without its mirror in the
  backward pass makes act 0 print "BUG, do not trust!", which is
  exactly what act 0 is for.)
- Feed act 2 a different sentence and read who listens to whom.
- Add sentences of your own domain and retrain; 45 sentences is a
  very small planet, and you can feel the model begging for more —
  that begging, at planetary scale, is the industry section above.

## Play 2 — industry practice: train a real GPT in PyTorch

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
10000, grammatical pseudo-Shakespeare (the default run stops at 3000
— run `train` again; it resumes where it left off). "Chat" means it
continues your
text in its only register — Elizabethan drama. It will not answer
questions: it is GPT without the RLHF step, which is precisely the
lesson. Read the InstructGPT paper in [ouyang/](ouyang/) to see what
turns this into an assistant.

Things to try:

- Watch attention earn its keep: set `N_LAYER = 1` and compare loss
  curves (delete `mini_gpt.pt` first — the checkpoint remembers the
  old shape and won't load into a different architecture).
- Replace `shakespeare.txt` with your own corpus — song lyrics, your code,
  Portuguese prose. It learns whatever distribution you feed it.
- Read `SelfAttention.forward`: a dozen lines. That's the mechanism behind the
  model you're talking to right now.
- Then do the full version: Karpathy's
  [*Let's build GPT*](https://www.youtube.com/@AndrejKarpathy) builds this
  same file live, and [nanoGPT](https://github.com/karpathy/nanoGPT)
  reproduces actual GPT-2 if you have the GPUs.

## Play 3 — your own model, for real

The obvious frustration at this point in the course deserves to be
said out loud: *you came all this way — can't you train your own
model and have a USEFUL conversation with it?* The honest arithmetic
first: a from-scratch GPT-3-class pretraining run is hundreds of
GPU-years; your laptop, running flat out, delivers about a
GPU-decade per decade. The scaling laws you just read are not a
pep talk — they are the bill. **But the industry doesn't pay that
bill twice either.** Nobody retrains from scratch: the expensive
pretraining produces a *base* model, and every assistant you've ever
used was then **made** from one by small, cheap, targeted training —
and that part fits on your machine. So here are the two trainings
you genuinely can do, plus the honest baseline:

**Rung 1 — from-scratch coherence (the TinyStories surprise).**
In 2023, Eldan & Li asked how small a model can be and still speak
*coherent English* — and the answer, if you shrink the **world**
instead of just the model, is "almost absurdly small": trained on
millions of synthetic children's stories that use only a
four-year-old's vocabulary, models of 1-10M parameters (mini_gpt's
size!) write fluent, grammatical, even *plot-consistent* little
stories. The paper is in [eldan-li/](eldan-li/), and the corpus is
free: swap it in for Shakespeare —

```bash
pip install datasets
python3 -c "from datasets import load_dataset; \
  open('play/tinystories.txt','w').write('\n'.join( \
  r['text'] for r in load_dataset('roneneldan/TinyStories', \
  split='train').select(range(50000))))"
python3 play/mini_gpt.py train --data play/tinystories.txt
python3 play/mini_gpt.py chat  --data play/tinystories.txt
```

— train overnight, and *weights you trained from random noise, on
your own machine,* will tell you a story about a little dog named
Spot. One honest calibration: mini_gpt sees 128 *characters* of
context (~25 words), far less than the paper's models, so expect
locally fluent sentences that lose the plot after two or three —
not the paper's full plot-consistent stories. Still: not useful;
genuinely coherent; entirely yours. That's the
from-scratch ceiling on a laptop, and reaching it feels better than
any downloaded model.

**Rung 2 — make your own assistant (the industry's actual move).**

```bash
pip install torch transformers datasets peft
python3 play/make_assistant.py chat --base    # the "before" photo
python3 play/make_assistant.py train          # overnight on CPU
python3 play/make_assistant.py chat           # the "after" — yours
```

Honest clock: on a GPU, minutes; on a free laptop CPU, plan for an
evening (and it's interruptible — Ctrl+C saves, and
`train --resume` continues the saved adapter instead of starting
over). On a *busy* CPU it
crawls, so the script takes `--maxlen 64 --batch 1 --steps 150
--lr 5e-4` for a leaner run that still teaches the format — fewer
tokens per step is the knob that matters, and examples that don't
fit are dropped rather than truncated (a truncated example loses its
end-of-text token, quietly un-teaching "stop when you've answered" —
the kind of detail you only learn by running things).

`make_assistant.py` downloads a real pretrained **base** model
(SmolLM2-135M — 135M parameters of someone else's megawatts, openly
licensed) and then runs *your* training loop on it: 2,000
human-written instruction→answer pairs (the public Dolly dataset — a
small cousin of InstructGPT's step-1 demonstrations), LoRA so that
only ~1.4% of the weights train (1.84M of 135M — the script prints
the exact figure; the rest stay frozen, which is why it fits in
laptop memory), and the same forward-loss-backward-nudge
loop as everything since chapter 10. Talk to the base model first:
it *continues* your words — ask a question, get three more
questions, or a drifting forum post. Then talk to yours: the same
mountain of weights, patched by an evening of your training, now
answers in turns and stops when it's done. The before/after is the
entire alignment story, felt in your own terminal — and the "after"
is a model *you* trained, kept in a few MB of adapter weights you
can back up, share, or keep retraining. (Swap in SmolLM2-360M, or
1.7B with any GPU, and the same script makes a visibly smarter
assistant. Add your own examples to the training set and it will
answer *your way* — that's all a persona ever was.)

**Rung 3 — the baseline, to feel the bill.** Now run a frontier-ish
open model for comparison: `ollama` serves 4-8B-parameter models
(Qwen, Llama, Gemma classes) on a laptop. The distance between your
135M assistant and that — and between that and the frontier — is the
scaling laws, experienced instead of plotted. You now know, from
your own hands, exactly which parts of a chatbot are ideas (you built
every one of them, in C) and which parts are purchased electricity.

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
- **Eldan & Li (2023), TinyStories** — how small can a model be and
  still speak coherent English? (Play 3's rung 1) —
  [eldan-li/eldan-li-2023-tinystories.pdf](eldan-li/eldan-li-2023-tinystories.pdf)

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
