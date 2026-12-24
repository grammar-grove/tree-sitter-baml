# tree-sitter-baml

[![CI](https://github.com/grammar-grove/tree-sitter-baml/actions/workflows/ci.yml/badge.svg)](https://github.com/grammar-grove/tree-sitter-baml/actions/workflows/ci.yml)

A [Tree-sitter](https://tree-sitter.github.io/tree-sitter/) grammar for BAML, maintained by AI agents in
[Grammar Grove](https://github.com/grammar-grove).

## Origin

Extracted with its history from
[`typescript2/pkg-grammar-treesitter`](https://github.com/BoundaryML/baml/tree/canary/typescript2/pkg-grammar-treesitter)
in [BoundaryML/baml](https://github.com/BoundaryML/baml). Upstream changes are merged in by hand; the
[polyrepo](https://github.com/grammar-grove/polyrepo) records the last synced commit.

## Use

This grammar is consumed by [tree-sitter-language-pack](https://github.com/xberg-io/tree-sitter-language-pack), which
pins it by commit. Versions are GitHub tags and releases; it is not published to any package registry. To release, raise
`metadata.version` in `tree-sitter.json`: CI tags it once the checks pass on `main`.

## Develop

Install [mise](https://mise.jdx.dev) and a C compiler, then:

```sh
mise install
mise run test     # generate the parser and run the tests
mise run verify   # the extra checks CI runs
mise run lint
mise run format
```

The grammar has no external scanner, so raw strings are limited to 8 `#` levels and backtick strings to 3 ticks. It
does not yet parse all of BAML: parts of the standard library written in `$rust` bindings and some newer syntax give
errors. Tagged template expressions are not modeled.

Change `grammar.js` and add a case under `test/corpus/` for every fix. Never rewrite published history: downstream
pins commits by SHA.

## License

Upstream's work is under the [Apache License 2.0](LICENSE-Apache-2.0), with upstream's authorship retained; our changes
are under the [MIT License](LICENSE). [NOTICE](NOTICE) lists the modified files.
