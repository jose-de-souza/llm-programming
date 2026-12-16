#!/usr/bin/env bash
# Re-download all primary sources into their chapter directories.
# Run from the repository root:  bash scripts/download-sources.sh
set -u
cd "$(dirname "$0")/.."

dl() { # dl <destination> <url>
  mkdir -p "$(dirname "$1")"
  if curl -sSL --max-time 180 -o "$1" "$2"; then echo "OK   $1"; else echo "FAIL $1"; fi
}

# 0 — python
dl 00-python/van-rossum/van-rossum-de-boer-1991-python-debut.pdf \
   "https://ir.cwi.nl/pub/18204/18204A.pdf"
dl 00-python/van-rossum/van-rossum-1995-python-tutorial.pdf \
   "https://ir.cwi.nl/pub/5007/05007D.pdf"

# 1 — math & logic
dl 01-math-logic/boole/boole-1854-laws-of-thought.pdf \
   "https://archive.org/download/aninvestigation00boolgoog/aninvestigation00boolgoog.pdf"

# 2 — computation
dl 02-computation/turing/turing-1936-on-computable-numbers.pdf \
   "https://www.cs.virginia.edu/~robins/Turing_Paper_1936.pdf"
dl 02-computation/shannon/shannon-1938-symbolic-analysis-relay-switching.pdf \
   "https://www.cs.virginia.edu/~evans/greatworks/shannon38.pdf"

# 3 — hardware
dl 03-hardware/moore/moore-1965-cramming-more-components.pdf \
   "https://www.cs.utexas.edu/~fussell/courses/cs352h/papers/moore.pdf"

# 4 — computers  (the Lovelace 1843 source is HTML, kept as a rendered PDF in git;
#     original: fourmilab.ch/babbage/sketch.html)
dl 04-computers/von-neumann/von-neumann-1945-first-draft-edvac.pdf \
   "https://web.mit.edu/STS.035/www/PDFs/edvac.pdf"
dl 04-computers/shannon/shannon-1948-mathematical-theory-of-communication.pdf \
   "https://people.math.harvard.edu/~ctm/home/text/others/shannon/entropy/entropy.pdf"

# 5 — code
dl 05-code/mccarthy/mccarthy-1960-recursive-functions-lisp.pdf \
   "http://www-formal.stanford.edu/jmc/recursive.pdf"

# 6 — the C language  (K&R the book has no legitimate free copy;
#     buy it. These two papers are Ritchie's own electronic reprints.)
dl 06-c-language/ritchie/ritchie-1993-development-of-the-c-language.pdf \
   "https://www.cs.tufts.edu/~nr/cs257/archive/dennis-ritchie/chist.pdf"
dl 06-c-language/ritchie-thompson/ritchie-thompson-1974-unix-time-sharing-system.pdf \
   "https://dsf.berkeley.edu/cs262/unix.pdf"

# 7 — algorithms  (Hoare's "Quicksort" is free at Oxford Academic,
#     https://academic.oup.com/comjnl/article/5/1/10/395338 , but their
#     site blocks automated downloads — fetch it in a browser)
dl 07-algorithms/dijkstra/dijkstra-1959-note-on-two-problems-in-connexion-with-graphs.pdf \
   "https://ir.cwi.nl/pub/9256/9256D.pdf"
dl 07-algorithms/cooley-tukey/cooley-tukey-1965-machine-calculation-of-complex-fourier-series.pdf \
   "https://web.stanford.edu/class/cme324/classics/cooley-tukey.pdf"

# 8 — internet
dl 08-internet/brin-page/brin-page-1998-anatomy-of-a-search-engine.pdf \
   "https://snap.stanford.edu/class/cs224w-readings/Brin98Anatomy.pdf"

# 8 note — Cerf & Kahn 1974 (TCP/IP): IEEE paywall, link-only in the README.
#     Berners-Lee 1989 is an HTML source, kept as a rendered PDF in git;
#     original: w3.org/History/1989/proposal.html

# 9 — statistics & ML
dl 09-statistics-ml/bayes/bayes-1763-essay-doctrine-of-chances.pdf \
   "https://www.york.ac.uk/depts/maths/histstat/essay.pdf"
dl 09-statistics-ml/rosenblatt/rosenblatt-1958-the-perceptron.pdf \
   "https://www.ling.upenn.edu/courses/cogs501/Rosenblatt1958.pdf"
dl 09-statistics-ml/weizenbaum/weizenbaum-1966-eliza.pdf \
   "https://cse.buffalo.edu/~rapaport/572/S02/weizenbaum.eliza.1966.pdf"
dl 09-statistics-ml/james-witten-hastie-tibshirani/james-et-al-introduction-to-statistical-learning-islr.pdf \
   "https://www.statlearning.com/s/ISLR-Seventh-Printing.pdf"
# Elements of Statistical Learning: free from the authors, behind a
# human-verification page: https://hastie.su.domains/ElemStatLearn/

# 10 — deep learning
dl 10-deep-learning/mcculloch-pitts/mcculloch-pitts-1943-logical-calculus.pdf \
   "https://www.cs.cmu.edu/~./epxing/Class/10715/reading/McCulloch.and.Pitts.pdf"
dl 10-deep-learning/rumelhart-hinton-williams/rumelhart-hinton-williams-1986-backpropagation.pdf \
   "https://www.cs.toronto.edu/~hinton/absps/naturebp.pdf"
dl 10-deep-learning/krizhevsky-sutskever-hinton/krizhevsky-2012-alexnet.pdf \
   "https://papers.nips.cc/paper_files/paper/2012/file/c399862d3b9d6b76c8436e924a68c45b-Paper.pdf"
dl 10-deep-learning/bengio/bengio-2003-neural-probabilistic-language-model.pdf \
   "https://www.jmlr.org/papers/volume3/bengio03a/bengio03a.pdf"
dl 10-deep-learning/mikolov/mikolov-2013-word2vec.pdf \
   "https://arxiv.org/pdf/1301.3781"
# LSTM (Hochreiter & Schmidhuber 1997): https://www.bioinf.jku.at/publications/older/2604.pdf
# (host had an expired TLS certificate at mirror time)

# 11 — transformers & LLMs
dl 11-transformers-llms/vaswani/vaswani-2017-attention-is-all-you-need.pdf   "https://arxiv.org/pdf/1706.03762"
dl 11-transformers-llms/bahdanau/bahdanau-2014-neural-mt-attention.pdf       "https://arxiv.org/pdf/1409.0473"
dl 11-transformers-llms/devlin/devlin-2018-bert.pdf                          "https://arxiv.org/pdf/1810.04805"
dl 11-transformers-llms/radford/radford-2019-gpt2-language-models.pdf \
   "https://cdn.openai.com/better-language-models/language_models_are_unsupervised_multitask_learners.pdf"
dl 11-transformers-llms/brown/brown-2020-gpt3-few-shot-learners.pdf          "https://arxiv.org/pdf/2005.14165"
dl 11-transformers-llms/kaplan/kaplan-2020-scaling-laws.pdf                  "https://arxiv.org/pdf/2001.08361"
dl 11-transformers-llms/hoffmann/hoffmann-2022-chinchilla-compute-optimal.pdf "https://arxiv.org/pdf/2203.15556"
dl 11-transformers-llms/ouyang/ouyang-2022-instructgpt-rlhf.pdf              "https://arxiv.org/pdf/2203.02155"
dl 11-transformers-llms/eldan-li/eldan-li-2023-tinystories.pdf                "https://arxiv.org/pdf/2305.07759"

echo "done."
