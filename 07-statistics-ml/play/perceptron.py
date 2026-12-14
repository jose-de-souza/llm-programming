#!/usr/bin/env python3
"""Rosenblatt's perceptron (1958), learning to read letters — no libraries.

A perceptron is one artificial neuron: multiply each input by a weight, add
them up, fire if the total crosses a threshold. The LEARNING rule is the
historic part: when it misfires, nudge every weight toward the right answer.
Below it learns to tell X from O in noisy 5x5 images. The weights start
random; the knowledge ends up IN the weights — nobody programs the rule.

    python3 perceptron.py
"""

import random

random.seed(2)

X_SHAPE = [
    "#...#",
    ".#.#.",
    "..#..",
    ".#.#.",
    "#...#",
]
O_SHAPE = [
    ".###.",
    "#...#",
    "#...#",
    "#...#",
    ".###.",
]


def to_pixels(shape):
    return [1 if c == "#" else 0 for row in shape for c in row]


def noisy(pixels, flips=2):
    """A fresh 'photo' of the letter: a few random pixels flipped."""
    p = pixels[:]
    for i in random.sample(range(len(p)), flips):
        p[i] = 1 - p[i]
    return p


def show(pixels):
    for r in range(5):
        print("   " + "".join("#" if pixels[5 * r + c] else "." for c in range(5)))


def predict(weights, bias, pixels):
    total = bias + sum(w * x for w, x in zip(weights, pixels))
    return 1 if total > 0 else 0          # 1 means "X", 0 means "O"


if __name__ == "__main__":
    X, O = to_pixels(X_SHAPE), to_pixels(O_SHAPE)
    weights = [random.uniform(-1, 1) for _ in range(25)]
    bias = 0.0
    lr = 0.1  # learning rate

    print("training on noisy examples...")
    for epoch in range(10):
        errors = 0
        for _ in range(40):
            label, pixels = random.choice([(1, noisy(X)), (0, noisy(O))])
            guess = predict(weights, bias, pixels)
            error = label - guess          # -1, 0, or +1
            if error:
                errors += 1
                # THE perceptron learning rule (Rosenblatt 1958):
                for i in range(25):
                    weights[i] += lr * error * pixels[i]
                bias += lr * error
        print(f"  epoch {epoch+1:2}: {errors} mistakes out of 40")
        if errors == 0:
            break

    print("\ntesting on letters it has never seen:")
    correct = 0
    for _ in range(200):
        label, pixels = random.choice([(1, noisy(X)), (0, noisy(O))])
        correct += predict(weights, bias, pixels) == label
    print(f"  accuracy: {correct}/200")

    sample = noisy(X)
    print("\none test image:")
    show(sample)
    print(f"  the neuron says: {'X' if predict(weights, bias, sample) else 'O'}")
    print("\nMinsky & Papert (1969) proved one neuron can never learn XOR —")
    print("fixing that needs LAYERS, which is chapter 08.")
