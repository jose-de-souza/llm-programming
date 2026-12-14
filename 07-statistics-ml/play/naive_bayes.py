#!/usr/bin/env python3
"""Bayes' 1763 theorem doing a modern job: a tiny spam filter, no libraries.

Bayes' rule:  P(spam | words) is proportional to P(words | spam) * P(spam).
We count word frequencies in a handful of labelled messages, then classify
new ones. This exact idea filtered your inbox for a decade before neural
networks took over — and 'probability of the next word' is also the core
question a language model answers.

    python3 naive_bayes.py
"""

import math
from collections import Counter

TRAINING = [
    ("spam", "win money now claim your free prize"),
    ("spam", "free money win big lottery prize now"),
    ("spam", "claim free prize click now winner"),
    ("ham",  "meeting at noon about the project budget"),
    ("ham",  "can you review my code before the meeting"),
    ("ham",  "lunch tomorrow then finish the project"),
]

TESTS = [
    "free prize waiting claim now",
    "review the budget before lunch",
    "win the project",
]


def train(examples):
    counts = {"spam": Counter(), "ham": Counter()}
    docs = Counter()
    for label, text in examples:
        docs[label] += 1
        counts[label].update(text.split())
    return counts, docs


def classify(text, counts, docs):
    vocab = set(counts["spam"]) | set(counts["ham"])
    scores = {}
    for label in ("spam", "ham"):
        total = sum(counts[label].values())
        # log P(label) + sum of log P(word | label), add-1 smoothing
        score = math.log(docs[label] / sum(docs.values()))
        for word in text.split():
            p = (counts[label][word] + 1) / (total + len(vocab))
            score += math.log(p)
        scores[label] = score
    # turn log-scores into a probability for display
    a, b = scores["spam"], scores["ham"]
    p_spam = 1 / (1 + math.exp(b - a))
    return ("spam" if p_spam > 0.5 else "ham"), p_spam


if __name__ == "__main__":
    counts, docs = train(TRAINING)
    for text in TESTS:
        label, p = classify(text, counts, docs)
        print(f"  {label.upper():4} (P_spam={p:.2f})  \"{text}\"")
    print("\nA 1763 theorem, counting, and logarithms — that's the whole")
    print("filter. Add your own training lines and watch it adapt.")
