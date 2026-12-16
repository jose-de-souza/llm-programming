# From Math to LLMs

**Eleven steps from Boole's algebra to a GPT you train yourself — with the
original groundbreaking papers, and something to build or run in every
chapter.**

Each chapter is a directory. Inside it you will find:

- `README.md` — the story of that step, **a full plain-prose explanation
  of the subject itself** (truth tables, Turing machines, how a
  transistor switches, pointers, Bayes' rule, backprop, attention —
  taught from scratch, no code required to follow), and a hands-on
  project
- one subdirectory per author holding the **original groundbreaking work**
  (downloaded PDF where redistribution allows, otherwise a link)
- `play/` — small, heavily commented programs to run, break and modify

No chapter assumes more than high-school math, and no chapter asks you
to read the original paper in order to understand the subject — the
README teaches it first; the paper is there for *after* you've got it,
when reading the original becomes a pleasure instead of a wall.

The languages follow the story: chapter 0 teaches just enough Python
to read everything that follows (it's numbered 0 because Python
counts from 0), the early chapters then play in Python for
instant gratification, chapter 6 teaches C itself, and chapters 7-9
then do everything in pure C (close to the machine, nothing hidden).
The AI chapters 10-11 keep their big demos in Python — the field's
de facto language — with one deliberate exception: **a chatbot,
built in chapter 9 from raw counts, is upgraded in pure C through
every remaining chapter** (embeddings in 10, a real transformer with
hand-written backprop in 11), so the road from counting to GPT is
walked with nothing hidden, until the final chapter hands you
PyTorch — the industry's tool — for the parts only scale can do.

## The chain

| # | Chapter | The breakthrough | You get to... |
|---|---------|------------------|----------------|
| 0 | [The Python language](00-python/) | van Rossum 1991 | learn the course's first language in an afternoon — names as sticky labels, the shapes of data, functions as values, errors you catch by name, classes and their dunders — with Python's first-ever published paper |
| 1 | [Math & formal logic](01-math-logic/) | Boole 1854, Frege 1879, Gödel 1931 | prove theorems by arithmetic on 0 and 1; encode "1+1=2" as a single integer, Gödel-style |
| 2 | [Theory of computation](02-computation/) | Turing 1936, Shannon 1937 | watch a Turing machine do binary arithmetic with nothing but a rule table |
| 3 | [Transistors & hardware](03-hardware/) | Shockley/Bardeen/Brattain 1947, Moore 1965 | **solder a 2-transistor LED flasher and a working NOT gate**; build an 8-bit adder out of NAND alone |
| 4 | [The stored-program computer](04-computers/) | von Neumann 1945, Lovelace 1843 | **write an executable in raw hex machine code** and run it; drive a toy CPU cycle by cycle |
| 5 | [Code: the ladder of languages](05-code/) | Hopper, Backus 1957, McCarthy 1960, Ritchie | run the *same* program in machine code, assembly, C, LISP and Python and count the ceremony |
| 6 | [The C language](06-c-language/) | Ritchie 1972, Kernighan & Ritchie 1978 | **watch a buffer overflow silently rewrite a bank balance** — then make it impossible; pointers, the stack and the heap, printed live from your own machine |
| 7 | [Algorithms: the cost of computation](07-algorithms/) | Dijkstra 1959, Hoare 1961, Cooley/Tukey 1965, Knuth 1968 | **everything in pure C**: data structures from `malloc` up, big-O races, GPS shortest paths, **a web crawler on raw sockets**, self-healing packet routing, and **an FFT image morph** |
| 8 | [Networks & the web](08-internet/) | Cerf/Kahn 1974, Berners-Lee 1989, Brin/Page 1998 | serve the web from ~100 lines of C and four system calls; run PageRank on a toy web |
| 9 | [Probability learns](09-statistics-ml/) | Bayes 1763, Rosenblatt 1958, Weizenbaum 1966 | build a spam filter from a 1763 theorem; train a one-neuron perceptron (26 numbers of C) to read X vs O; **talk to a chatbot built from nothing but counts** — it learns your phrasing as you type |
| 10 | [Neural networks](10-deep-learning/) | Rumelhart/Hinton/Williams 1986, AlexNet 2012 | **train a from-scratch network to read letters** (every line of backprop visible), then **a CNN that recognizes animals in photos**; the chatbot returns with learned word-vectors (pure C) |
| 11 | [Transformers & LLMs](11-transformers-llms/) | Vaswani 2017, GPT-2/3, InstructGPT 2022 | **train a transformer written in ~700 lines of C — it checks its own calculus, then shows you its attention**; then train a real GPT in PyTorch, and **fine-tune an open base model into your own assistant** — weights you trained, answering your way |

## Quick start

```bash
# no dependencies: pure Python
python3 00-python/play/names.py
python3 01-math-logic/play/boolean_algebra.py
python3 02-computation/play/turing_machine.py
python3 03-hardware/play/nand_computer.py
python3 04-computers/play/toy_cpu.py

# run raw machine code (chapter 4 explains every byte)
cd 04-computers/play
xxd -r -p hello.hex > hello && chmod +x hello && ./hello
cd ../..

# chapters 6-9 are pure C: pointers, data structures, a crawler on raw
# sockets, a web server, an FFT image morph, a perceptron, a chatbot
cd 06-c-language/play
gcc -Wall -Wextra -O2 -o bounds bounds.c && ./bounds
cd ../../07-algorithms/play
gcc -Wall -Wextra -O2 -o crawler crawler.c && ./crawler
gcc -Wall -Wextra -O2 -o fft_morph fft_morph.c -lm && ./fft_morph
cd ../../08-internet/play
gcc -Wall -Wextra -O2 -o pagerank pagerank.c && ./pagerank
gcc -Wall -Wextra -O2 -o tiny_server tiny_server.c && ./tiny_server 8000  # then: curl localhost:8000
cd ../../09-statistics-ml/play
gcc -Wall -Wextra -O2 -o perceptron perceptron.c && ./perceptron
gcc -Wall -Wextra -O2 -o chatbot chatbot.c -lm && ./chatbot
cd ../..

# the neural chapters (numpy, then pytorch)
pip install numpy
python3 10-deep-learning/play/letters_nn.py
pip install torch torchvision
python3 10-deep-learning/play/animals_cnn.py
python3 11-transformers-llms/play/mini_gpt.py train   # then: chat
```

## The primary sources

Every chapter directory contains the era's landmark publications as PDF,
named `author-year-title.pdf`, each listed and put in context in the
chapter README. Four could not be mirrored (noted in chapters 7, 8, 9 and 10); a
re-download script for everything that was mirrored is in [scripts/download-sources.sh](scripts/download-sources.sh).

> **A note on rights:** the papers are included for study convenience.
> Some (the pre-1930 works) are public domain; most of the rest are
> distributed free of charge by their authors or publishers at the linked
> original locations, but formal redistribution rights vary. If you fork
> this repository for anything beyond personal study, prefer deleting the
> PDFs and using the download script.

## Where to go deeper

Each chapter README ends with a **Going deeper** section: videos
(3Blue1Brown, Karpathy, Ben Eater, Computerphile), free books and courses
(Nand2Tetris, SICP, fast.ai, the Deep Learning book), and the best paid
material (Petzold's *Code*, *The Annotated Turing*, Coursera
specializations) — ordered free-first.
