[Index](../README.md) | Previous: [07 Algorithms](../07-algorithms/README.md) | Next: [09 Probability Learns](../09-statistics-ml/README.md)

# Chapter 8 — The network effect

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
corpus.** GPT-class models (chapter 11) are trained mostly on crawled web
text ([Common Crawl](https://commoncrawl.org/) descends directly from the
crawlers of this era). No web, no training data, no LLMs.

### The high-school bridge

Two everyday pictures carry the whole chapter. First, **envelopes
inside envelopes**: you write a letter (the web page), seal it in an
envelope addressed "HTTP" (which request, which page), seal *that*
inside one addressed "TCP" (byte numbers, so torn-up mail can be
reassembled), and that inside one addressed "IP" (which machine on
Earth). Every mail room on the way reads **only the outermost
envelope** — that's why the routers in the middle never need to know
what a web page is, and why the web could be invented without asking
them. Second, **importance as a fraction of time**: if a tireless
tourist wandered a city forever, taking random streets, the squares
where they spend the most time are, by any honest measure, the
central ones. No opinion involved — just counting where the walk
goes. That counting is PageRank, and the only math it needs is
sharing (a page's score splits evenly among its links) and
averaging, repeated until the numbers sit still.

## The network, explained

### Packets: the un-phone-call

The telephone network, the obvious model to copy in 1970, worked by
**circuits**: for the duration of a call, a physical path of wires was
reserved end to end for you, idle silences included. Computer traffic is
bursty — a request, a pause, a reply — so reserving a line wastes almost
all of it. The alternative (Baran, Davies, and the ARPANET): chop every
message into **packets** of at most ~1500 bytes, each stamped with its
destination address, and let each one find its own way. Routers in the
middle hold no reservations and know nothing about your conversation;
each just reads a packet's address and forwards it one hop in roughly
the right direction, like a postal sorting office. Packets from
thousands of conversations interleave on the same wires; if a router
dies, the next packets simply route around it. The price is a new kind
of unreliability — packets can arrive late, out of order, duplicated,
or not at all — and the signature move of internet engineering is
*accepting* that chaos at the bottom and repairing it higher up.

### TCP/IP: a layer cake, with repair in the middle

Cerf and Kahn's 1974 insight was to split the job in two:

- **IP** (Internet Protocol) does only addressing-and-forwarding of
  single packets, with **no promises** — "best effort." Because it
  demands so little, *anything* can carry it: copper, fiber, radio,
  satellite. That minimalism is what lets networks of different
  ownership and technology interconnect into an inter-net, with nobody
  in charge of the whole.
- **TCP** (Transmission Control Protocol) runs only in the two end
  computers — the middle of the network never sees it — and
  manufactures reliability out of IP's chaos: it numbers every byte,
  the receiver acknowledges what arrived, the sender re-sends what
  isn't acknowledged in time, and the numbering lets the receiver
  reassemble everything in order and discard duplicates. Programs above
  TCP see a clean, ordered stream of bytes, as if a dedicated wire
  existed. It's a *simulation* of the telephone circuit, rebuilt in
  software at the edges.

Layering is the deep lesson, and it should feel familiar: each layer is
an abstraction built on a messier one below, exactly like chapter 5's
ladder of languages. When you load a page, HTTP rides on TCP, TCP on
IP, IP on whatever wire or radio is handy — and each layer can be
redesigned without disturbing the others (the web didn't ask the
routers' permission to exist).

Watch TCP earn its keep on one tiny transfer. Your message is 5,000
bytes; it leaves as five numbered packets, bytes 1-1000, 1001-2000,
and so on. Packets 1, 2, 4, 5 arrive; **packet 3 evaporates** at some
congested router (IP made no promises). The receiver acknowledges
what it can use in order — "I have everything up to byte 2000" — and
keeps saying so as 4 and 5 land (it stores them; it just can't *pass
them up* yet, because the stream must be in order). The sender,
seeing the acknowledgement stuck at 2000 past its timeout, re-sends
packet 3 alone; it arrives, the receiver slots it in between 2 and
4, acknowledges byte 5000, done. The program upstairs saw nothing —
just 5,000 clean bytes — and that invisibility, repaired chaos
below and a calm stream above, is the entire product. (If the
re-sent packet's twin *also* shows up later — IP can duplicate,
too — the byte numbers expose it as old news and it's dropped.)

### The web: three small inventions on top

By 1989 the internet moved bytes between any two machines, but
information lived in incompatible silos: every system had its own login,
format, and software. Berners-Lee's proposal (written to manage CERN's
documentation, cover-sheet verdict: *"vague but exciting"*) added three
deliberately thin standards:

- the **URL** — one universal naming scheme for any document anywhere:
  protocol, machine, path (`http://host/page`). Humble, and arguably
  the most consequential of the three: one global namespace for
  knowledge.
- **HTML** — a text format whose one essential feature is the link: "the
  words 'see here' point at *this URL*." Documents could now cite each
  other across the planet, clickably.
- **HTTP** — a protocol so simple it fits in a sentence: the client
  opens a TCP connection and sends `GET /page`; the server replies with
  a status line (`200 OK`, or the famous `404 Not Found`), some
  headers, a blank line, and the document. In plain readable text. Run
  Play 1 below with `curl -v` and you will watch, byte for byte,
  the exchange this paragraph just described — it has barely changed
  since 1990.

Note what's *missing*: no central registry of pages, no quality control,
no fees, no permission. Anyone could serve, anyone could link. That
openness is why it grew like nothing before it — and why, within a
decade, its size created a new problem.

### PageRank: importance as probability

By 1998 Google's first index held 24 million pages (the web itself was
already several times larger). Keyword search alone drowns: ten
thousand pages contain your words — which first? Early engines ranked by
word frequency, which page authors promptly gamed (invisible repeated
keywords, etc.). Brin and Page's move: stop trusting what a page *says
about itself*; trust what **other pages say about it**, in the one
signal that's expensive to fake at scale — the links. A link is a vote.
But not an equal vote: a link *from an important page* counts more.
That's circular — importance defined by importance — and the circle is
exactly what the math resolves.

Picture a **random surfer** who starts anywhere and forever clicks a
random link on whatever page they're on (with a small twist: ~15% of
the time they get bored and jump to a page chosen completely at
random — that detour keeps them from being trapped in dead ends). A
page's **PageRank is the fraction of eternity the surfer spends on
it.** Mathematically you find it by iteration: start every page equal;
then repeatedly let each page split its current rank among the pages
it links to, collect, and repeat. Rank flows along links like water
finding level, and after a few dozen rounds the numbers stop changing —
they *converge* to the answer (the fixed point; in linear-algebra
language, an eigenvector, computed by exactly this
"multiply-and-repeat" — the same operation, it turns out, that chapters
10-11 spend billions of: multiply a vector by a matrix, repeat).

One round, by hand, on Play 2's six-page web, so the mechanism is
yours. Everyone starts at rank 1/6. Three pages link to `home`:
`about` (whose only link it is, so home receives about's whole 1/6),
`blog` (which has three links, so home gets a third of blog's rank:
1/18) and `orphan` (its only link: 1/6). Votes arriving at home:
1/6 + 1/18 + 1/6 ≈ 0.389. Now the bored-surfer correction — 15% of
rank is redistributed evenly, 85% flows along links:

```
home = 0.15/6 + 0.85 × 0.389 = 0.025 + 0.331 = 0.356
```

Run the play and read iteration 1: `home=0.356`. The same arithmetic,
six pages at a time, twenty times over — that's the whole engine that
organized the web. (By iteration 20 home has settled back to 0.247:
its first-round bonanza came partly from `orphan`, whose own rank —
nobody links to it — collapses to the bored-jump floor of 0.025,
taking its donation down with it. Early iterations are gossip;
convergence is the audit.)

The self-referential definition became a self-correcting defense:
making a page *look* important now requires links from genuinely
important pages, which are precisely the ones that won't link to junk
(Play 2 lets you attempt the scam and watch it fail). To compute
PageRank at all, Google had to download and store the whole web on its
own machines — the **crawl** — and that pipeline, built for ranking,
turned out to be the step that made chapter 11 possible: a copy of
humanity's writing, machine-readable, in one place.

## Play 1 — serve the web from one C file

```bash
cd play
gcc -Wall -Wextra -O2 -o tiny_server tiny_server.c && ./tiny_server
# then visit http://localhost:8000 in a browser, and also try:
curl -v http://localhost:8000/hello
```

(From chapter 6 onward the examples are C; this one is the four system
calls — `socket`, `bind`, `listen`, `accept` — with nothing hidden.)
The `-v` output shows the whole 1990 design, still running the world:
`GET /hello`, `200 OK`, headers, blank line, page. It's text all the
way down — and the server prints every **raw request** it receives,
so you see exactly what your browser says. Ask for `/secret` and
meet the *other* famous status line, 404. Change the HTML; add a
route. Then run the bounds experiment in the right order: fire a
3000-byte path at it first — it survives, because the `%255s` in
the `sscanf` is chapter 6's bounds discipline already standing
guard. Now delete the `255` and fire again: you've re-created the
bug class that ate the 1990s web. The fix is putting the fence
back.

## Play 2 — PageRank on a web you control

```bash
gcc -Wall -Wextra -O2 -o pagerank pagerank.c && ./pagerank
```

A six-page "web" and the actual 1998 algorithm, twice over: first the
iteration (watch it converge in a dozen rounds of multiply-and-add,
with the sum column proving rank is only ever moved, never created) —
then the **brute-force check**: an actual random surfer takes one
million random clicks, the program tallies where the time went, and
the counted fractions match the algebra to three decimals. The
iteration is clever; the surfer is the *definition*. When a clever
method and a dumb count agree, you can trust both.

Things to try:

- Add a page that *everyone* links to; watch it shoot to #1. Then add
  a page with *no outgoing links* and watch the iteration's sum column
  deflate (the surfer survives it: stuck, it jumps anywhere — the same
  patch real engines apply to the algebra).
- Build a "link farm" of pages pointing at your page — then notice your
  farm's pages have no incoming links themselves, so they have little rank
  to give. You've just rediscovered 25 years of SEO warfare.
- Check the hand calculation from the prose: iteration 1 should print
  `home=0.356`. Then change `DAMPING` to 1.0 (no bored jumps) and
  watch what happens to `orphan` — and to convergence.
- Cut the million clicks to ten thousand and the match degrades to ~2
  decimals; raise it to ten million and it sharpens. You've met the
  law of large numbers, which is chapter 9's opening act.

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
  (1974)** — TCP/IP's founding paper (IEEE holds it behind a paywall,
  so it isn't mirrored here); the story, told by the people who did
  it, in the Internet Society's
  [Brief History of the Internet](https://www.internetsociety.org/internet/history-internet/brief-history-internet/).

## Going deeper

- 🎬 [Computerphile](https://www.youtube.com/@Computerphile) — packet
  switching, DNS, TCP, HTTPS.
- 🌐 [Common Crawl](https://commoncrawl.org/) — poke at the actual corpus
  LLMs eat.
- 📖 Hafner & Lyon, *Where Wizards Stay Up Late* — the ARPANET story.
- 📖 Berners-Lee, *Weaving the Web* — first person.

**Next:** [Chapter 9 — Probability learns](../09-statistics-ml/), where
programs stop being written and start being *trained*.
