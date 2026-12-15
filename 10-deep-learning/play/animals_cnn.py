#!/usr/bin/env python3
"""Recognizing animals in photographs: a small AlexNet descendant.

Krizhevsky, Sutskever & Hinton (2012) won ImageNet with a convolutional
network trained on GPUs. This is the same species of model, laptop-sized,
trained on the animal classes of CIFAR-10 (60,000 real 32x32 photos; the
~170 MB dataset downloads itself on first run). Convolutions slide small
learned filters across the image — edge detectors emerge in layer 1,
textures in layer 2, 'furry ear' in layer 3, exactly the hierarchy that
made 2012 the turning point.

    pip install torch torchvision        # CPU build is fine
    python3 animals_cnn.py               # ~10-20 min on a laptop CPU
    python3 animals_cnn.py --epochs 1    # quick taste (~2 min, lower accuracy)

Expect roughly 75-85% test accuracy after 5 epochs — on PHOTOGRAPHS,
with 6 classes. Chance would be 17%.
"""

import argparse

import torch
import torch.nn as nn
import torch.nn.functional as F
import torchvision
import torchvision.transforms as T

ANIMALS = {2: "bird", 3: "cat", 4: "deer", 5: "dog", 6: "frog", 7: "horse"}


class SmallNet(nn.Module):
    """Three convolution blocks then a classifier — AlexNet's silhouette."""

    def __init__(self, n_classes):
        super().__init__()
        self.features = nn.Sequential(
            nn.Conv2d(3, 32, 3, padding=1), nn.ReLU(), nn.MaxPool2d(2),   # 32->16
            nn.Conv2d(32, 64, 3, padding=1), nn.ReLU(), nn.MaxPool2d(2),  # 16->8
            nn.Conv2d(64, 128, 3, padding=1), nn.ReLU(), nn.MaxPool2d(2), # 8->4
        )
        self.classifier = nn.Sequential(
            nn.Flatten(), nn.Linear(128 * 4 * 4, 256), nn.ReLU(),
            nn.Dropout(0.5), nn.Linear(256, n_classes),
        )

    def forward(self, x):
        return self.classifier(self.features(x))


def animal_subset(dataset):
    """Keep only the 6 animal classes and renumber their labels 0..5."""
    remap = {old: new for new, old in enumerate(ANIMALS)}
    idx = [i for i, (_, y) in enumerate(zip(dataset.data, dataset.targets))
           if y in remap]
    dataset.data = dataset.data[idx]
    dataset.targets = [remap[dataset.targets[i]] for i in idx]
    return dataset


def dump_filters(model, n=6):
    """Print the first layer-1 filters as 3x3 numbers. After training,
    look for rows/columns of opposite sign: those are edge detectors,
    and nobody asked for them — backprop sculpted them out of noise
    (AlexNet's figure 3, reproduced on your desk)."""
    w = model.features[0].weight.detach().cpu().mean(dim=1)  # avg RGB -> (32,3,3)
    print(f"\nlayer-1 filters, the first {n} of 32 (3x3 weights, RGB-averaged):")
    for row in range(3):
        line = "   ".join(" ".join(f"{w[f, row, col]:+.2f}" for col in range(3))
                          for f in range(n))
        print("  " + line)
    print("  (a filter with one side + and the other side - fires on an edge;")
    print("   re-run --filters after more epochs and watch them sharpen)")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--epochs", type=int, default=5)
    ap.add_argument("--filters", action="store_true",
                    help="skip training: load animals.pt, show layer-1 filters")
    args = ap.parse_args()

    if args.filters:
        model = SmallNet(len(ANIMALS))
        model.load_state_dict(torch.load("animals.pt", map_location="cpu"))
        dump_filters(model)
        return

    device = "cuda" if torch.cuda.is_available() else "cpu"
    norm = T.Normalize((0.5, 0.5, 0.5), (0.5, 0.5, 0.5))
    train_tf = T.Compose([T.RandomHorizontalFlip(), T.ToTensor(), norm])
    test_tf = T.Compose([T.ToTensor(), norm])

    train_set = animal_subset(torchvision.datasets.CIFAR10(
        "./data", train=True, download=True, transform=train_tf))
    test_set = animal_subset(torchvision.datasets.CIFAR10(
        "./data", train=False, download=True, transform=test_tf))
    train_loader = torch.utils.data.DataLoader(train_set, 128, shuffle=True)
    test_loader = torch.utils.data.DataLoader(test_set, 256)

    model = SmallNet(len(ANIMALS)).to(device)
    opt = torch.optim.Adam(model.parameters(), lr=1e-3)
    names = list(ANIMALS.values())

    for epoch in range(args.epochs):
        model.train()
        for i, (x, y) in enumerate(train_loader):
            x, y = x.to(device), y.to(device)
            loss = F.cross_entropy(model(x), y)
            opt.zero_grad()
            loss.backward()          # backprop — same 1986 algorithm,
            opt.step()               # now through convolutions
            if i % 50 == 0:
                print(f"epoch {epoch+1} batch {i:3}  loss={loss.item():.3f}")

        model.eval()
        correct = total = 0
        confusion = torch.zeros(6, 6, dtype=torch.int32)
        with torch.no_grad():
            for x, y in test_loader:
                pred = model(x.to(device)).argmax(1).cpu()
                correct += (pred == y).sum().item()
                total += len(y)
                for t, p in zip(y, pred):
                    confusion[t, p] += 1
        print(f"epoch {epoch+1}: test accuracy {correct/total:.1%}")

    print("\nconfusion matrix (rows = truth, columns = the network's guess):")
    print("        " + " ".join(f"{n:>6}" for n in names))
    for i, n in enumerate(names):
        print(f"  {n:>6}" + " ".join(f"{confusion[i, j]:6d}" for j in range(6)))
    print("\nNotice cat/dog confusions — the network makes HUMAN-like errors.")
    torch.save(model.state_dict(), "animals.pt")
    print("weights saved to animals.pt")
    dump_filters(model)


if __name__ == "__main__":
    main()
