[Index](../README.md) | Previous: [05 Code: The Ladder of Languages](../05-code/README.md) | Next: [07 Probability Learns](../07-statistics-ml/README.md)

# Chapter 6 — The network effect

Three layers, three decades:

1. **The internet** (Cerf & Kahn, 1974): TCP/IP lets any network of
   networks move packets to any machine, with no one in charge.
2. **The web** (Berners-Lee, 1989): a thin, universal format (HTML),
   address scheme (URL) and protocol (HTTP) on top of TCP — proposed in an
   internal CERN memo whose cover sheet famously says *"vague but
   exciting"*.
3. **Search** (Brin & Page, 1998): once the web existed, finding things in
   it became the problem; PageRank solved it with linear algebra and
   built the industrial web-crawling pipeline.

This chapter is the unsung hero of the LLM story: **the web is the
corpus.** GPT-class models (chapter 9) are trained mostly on crawled web
text ([Common Crawl](https://commoncrawl.org/) descends directly from the
crawlers of this era). No web, no training data, no LLMs.

## Play 1 — serve the web from one file

```bash
python3 play/tiny_server.py
# then visit http://localhost:8000 in a browser, and also try:
curl -v http://localhost:8000/hello
```

The `-v` output shows the whole 1990 design, still running the world:
`GET /hello`, `200 OK`, headers, blank line, page. It's text all the way
down. Watch the server log each request; change the HTML; add a route.

## Play 2 — PageRank on a web you control

```bash
python3 play/pagerank.py
```

A six-page "web" and the actual 1998 algorithm: a random surfer follows
links; pages are ranked by where the surfer ends up. Watch it converge in
a dozen iterations of multiply-and-add.

- Add a page that *everyone* links to; watch it shoot to #1.
- Build a "link farm" of pages pointing at your page — then notice your
  farm's pages have no incoming links themselves, so they have little rank
  to give. You've just rediscovered 25 years of SEO warfare.

## The groundbreaking works

- **Berners-Lee, "Information Management: A Proposal" (1989)** —
  [berners-lee/berners-lee-1989-information-management-proposal.pdf](berners-lee/berners-lee-1989-information-management-proposal.pdf)
  (rendered from [the original at w3.org](https://www.w3.org/History/1989/proposal.html)).
- **Brin & Page, "The Anatomy of a Large-Scale Hypertextual Web Search
  Engine" (1998)** —
  [brin-page/brin-page-1998-anatomy-of-a-search-engine.pdf](brin-page/brin-page-1998-anatomy-of-a-search-engine.pdf).
  Appendix A frets about advertising-funded search engines being
  "inherently biased." Read it twice.
- **Cerf & Kahn, "A Protocol for Packet Network Intercommunication"
  (1974)** — TCP/IP; the story, told by the people who did it, in the
  Internet Society's [Brief History of the Internet](https://www.internetsociety.org/internet/history-internet/brief-history-internet/).

## Going deeper

- 🎬 [Computerphile](https://www.youtube.com/@Computerphile) — packet
  switching, DNS, TCP, HTTPS.
- 🌐 [Common Crawl](https://commoncrawl.org/) — poke at the actual corpus
  LLMs eat.
- 📖 Hafner & Lyon, *Where Wizards Stay Up Late* — the ARPANET story.
- 📖 Berners-Lee, *Weaving the Web* — first person.

**Next:** [Chapter 7 — Probability learns](../07-statistics-ml/), where
programs stop being written and start being *trained*.
