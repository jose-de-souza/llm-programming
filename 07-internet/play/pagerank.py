#!/usr/bin/env python3
"""PageRank on a six-page toy web — the algorithm from Brin & Page (1998).

The idea in one sentence: a page is important if important pages link to it.
Imagine a 'random surfer' who follows a random link 85% of the time and
jumps to a random page 15% of the time; PageRank is the fraction of eternity
the surfer spends on each page. Below, watch the ranking converge in a few
iterations of nothing but multiplication and addition.

    python3 pagerank.py
"""

# a tiny web: page -> pages it links to
WEB = {
    "home":    ["about", "blog"],
    "about":   ["home"],
    "blog":    ["home", "post1", "post2"],
    "post1":   ["blog", "post2"],
    "post2":   ["blog"],
    "orphan":  ["home"],          # links out, but nobody links to it
}

DAMPING = 0.85


def pagerank(web, iterations=20):
    pages = list(web)
    n = len(pages)
    rank = {p: 1 / n for p in pages}          # start: all pages equal
    for it in range(iterations):
        new = {}
        for p in pages:
            # votes arriving at p: each linker shares its rank equally
            incoming = sum(rank[q] / len(web[q]) for q in pages if p in web[q])
            new[p] = (1 - DAMPING) / n + DAMPING * incoming
        rank = new
        top = max(rank, key=rank.get)
        print(f"iteration {it+1:2}: top={top:<6} " +
              " ".join(f"{p}={rank[p]:.3f}" for p in pages))
    return rank


if __name__ == "__main__":
    rank = pagerank(WEB)
    print("\nfinal ranking:")
    for p in sorted(rank, key=rank.get, reverse=True):
        bar = "#" * int(rank[p] * 120)
        print(f"  {p:<7} {rank[p]:.3f} {bar}")
    print("\nAdd a page, add links, re-run. Google in 1998 was this idea")
    print("plus crawling the actual web — the corpus LLMs now train on.")
