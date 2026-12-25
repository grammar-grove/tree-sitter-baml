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

The external scanner only applies BAML's line-break rules: a call, index or template tag never continues on a new line,
and a `-` glued to its operand starts a new expression there.

### Known limitations

- Raw strings are limited to 8 `#` levels, as in BAML's TextMate grammar, and backtick strings to 5 ticks: each level
  is its own set of tokens.
- A glued `-` after a line break also ends the expression inside `(..)` and `[..]`, where BAML reads a subtraction: the
  scanner cannot see which delimiters are open. Write `- x`.
- For the same reason a `{` on the next line continues a constructor, so `name` followed by a line with `{ other }`
  reads as one. BAML does so only inside delimiters.
- A block comment that spans lines does not count as a line break: a scanner keeps state only with a token it emits, and
  comments are not its tokens.

Change `grammar.js` and add a case under `test/corpus/` for every fix. Never rewrite published history: downstream
pins commits by SHA.

## License

Upstream's work is under the [Apache License 2.0](LICENSE-Apache-2.0), with upstream's authorship retained; our changes
are under the [MIT License](LICENSE). [NOTICE](NOTICE) lists the modified files.
