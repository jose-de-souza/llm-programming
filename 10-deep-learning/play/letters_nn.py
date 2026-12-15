#!/usr/bin/env python3
"""A real neural network, trained by backpropagation, reading letters.

This is the Rumelhart-Hinton-Williams (1986) recipe with nothing hidden:
one hidden layer, the forward pass, the backward pass (the four lines
marked BACKPROP), and gradient descent. It learns to read the letters
A C E H L T from noisy 7x5 images. One perceptron (chapter 9) cannot do
this; one hidden layer can — that is the whole deep learning story in
miniature.

    pip install numpy          (the only dependency)
    python3 letters_nn.py
"""

import numpy as np

rng = np.random.default_rng(0)

LETTERS = {
    "A": ["..#..", ".#.#.", "#...#", "#...#", "#####", "#...#", "#...#"],
    "C": [".####", "#....", "#....", "#....", "#....", "#....", ".####"],
    "E": ["#####", "#....", "#....", "####.", "#....", "#....", "#####"],
    "H": ["#...#", "#...#", "#...#", "#####", "#...#", "#...#", "#...#"],
    "L": ["#....", "#....", "#....", "#....", "#....", "#....", "#####"],
    "T": ["#####", "..#..", "..#..", "..#..", "..#..", "..#..", "..#.."],
}
NAMES = list(LETTERS)


def bitmap(shape):
    return np.array([[1.0 if c == "#" else 0.0 for c in row] for row in shape]).ravel()


def make_dataset(n_per_letter, noise_flips):
    """Noisy 'photographs': the clean letter with a few pixels flipped."""
    xs, ys = [], []
    for label, shape in enumerate(LETTERS.values()):
        clean = bitmap(shape)
        for _ in range(n_per_letter):
            x = clean.copy()
            idx = rng.choice(35, size=noise_flips, replace=False)
            x[idx] = 1 - x[idx]
            xs.append(x)
            ys.append(label)
    return np.array(xs), np.array(ys)


def softmax(z):
    e = np.exp(z - z.max(axis=1, keepdims=True))
    return e / e.sum(axis=1, keepdims=True)


if __name__ == "__main__":
    X_train, y_train = make_dataset(n_per_letter=200, noise_flips=3)
    X_test, y_test = make_dataset(n_per_letter=50, noise_flips=3)

    n_in, n_hidden, n_out = 35, 16, len(LETTERS)
    W1 = rng.normal(0, 0.5, (n_in, n_hidden))   # the network IS these
    b1 = np.zeros(n_hidden)                     # four arrays of numbers.
    W2 = rng.normal(0, 0.5, (n_hidden, n_out))  # training = adjusting them.
    b2 = np.zeros(n_out)
    lr = 0.5

    # ---- the "before" photo: what do random weights know?
    h_t = np.tanh(X_test @ W1 + b1)
    acc0 = (softmax(h_t @ W2 + b2).argmax(axis=1) == y_test).mean()
    print(f"before training   test accuracy={acc0:.1%}   "
          f"(6 letters, so guessing is ~16.7%)")

    for epoch in range(30):
        # ---- forward pass: pixels -> hidden layer -> letter scores
        h = np.tanh(X_train @ W1 + b1)
        p = softmax(h @ W2 + b2)

        # ---- loss: how wrong are we? (cross-entropy)
        loss = -np.log(p[np.arange(len(y_train)), y_train]).mean()

        # ---- BACKPROP: the 1986 algorithm. Each line is the chain rule.
        d_scores = p.copy()
        d_scores[np.arange(len(y_train)), y_train] -= 1      # dLoss/dscores
        d_scores /= len(y_train)
        dW2 = h.T @ d_scores                                 # dLoss/dW2
        d_hidden = (d_scores @ W2.T) * (1 - h ** 2)          # through tanh
        dW1 = X_train.T @ d_hidden                           # dLoss/dW1

        # ---- gradient descent: nudge every weight downhill
        W2 -= lr * dW2;  b2 -= lr * d_scores.sum(axis=0)
        W1 -= lr * dW1;  b1 -= lr * d_hidden.sum(axis=0)

        if epoch % 5 == 0 or epoch == 29:
            h_t = np.tanh(X_test @ W1 + b1)
            acc = (softmax(h_t @ W2 + b2).argmax(axis=1) == y_test).mean()
            print(f"epoch {epoch:2}  loss={loss:.3f}  test accuracy={acc:.1%}")

    # ---- read one letter it has never seen
    x = X_test[rng.integers(len(X_test))]
    for r in range(7):
        print("   " + "".join("#" if v else "." for v in x[5 * r:5 * r + 5]))
    probs = softmax((np.tanh(x @ W1 + b1) @ W2 + b2)[None, :]).ravel()
    guess = NAMES[int(probs.argmax())]
    print(f"   the network reads: {guess}  "
          f"({', '.join(f'{n}:{p:.2f}' for n, p in zip(NAMES, probs))})")
    print("\nIncrease noise_flips, shrink n_hidden, add letters — break it")
    print("and fix it. For photographs of animals, see animals_cnn.py.")
