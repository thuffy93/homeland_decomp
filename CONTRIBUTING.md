# Contributing

Contributions are welcome, with or without AI tools. The same rules apply to everyone.

- **Code:** [`docs/guides/workflow.md`](docs/guides/workflow.md) explains how the repository works and how to land a
  change. Every function matches, and a change has to keep it that way.
- **The gate:** run `python3 tools/gate.py` before every commit. It rebuilds the game and passes only if
  all five binaries have the right SHA-1 and no function got worse. The second check needs a baseline: after
  your first build, before you change anything, run `python3 tools/gate.py --save-baseline`.
- **Two versions:** the gate checks the Japanese version, `GHEJ91`. If you have the English r3 disc, check that version
  too when you change a text, a shared header or `configure.py`:
  `python3 configure.py -v GHEE91 && python3 tools/gate.py --version GHEE91`, then `python3 configure.py` to go back.
  If you only have one of the two discs, say so in your pull request.
- **The rules** for source, names and outside material are in [`AGENTS.md`](AGENTS.md). They are written for
  agents, but hold for people too. In short: no fake matches, names need evidence, no game data, and no
  outside code without a licence that allows it.
- **Translation:** read [`translation/README.md`](translation/README.md) and keep to the
  [glossary](translation/GLOSSARY.md).
- **Documentation:** add new pages to the index in [`docs/README.md`](docs/README.md).

Useful things to do: replace a guessed name with a better one and say what it is based on
(the [rename tools](tools/codegen/README.md#renaming) change it everywhere), find a
plainer form for a function marked `MATCHING FORM`, or correct a page that is wrong.
