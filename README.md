# Bloodle

Turn a Markdown note into an EPUB on your own machine. Bloodle is a command-line tool written in [Blood](https://blood-lang.org/). Conversion works offline, with no account or background service.

## Build

Install Blood 0.0.26 and its native build prerequisites (Xcode Command Line Tools on Apple Silicon macOS 15+, or Clang 16+ on Linux). From this directory:

```sh
blood check
blood test
blood build -o bloodle
```

## Convert a note

```sh
./bloodle convert README.md -o guide.epub
printf 'One **small** note.\n' | ./bloodle convert - -o note.epub --title 'Weekend reading'
```

Use `-` for standard input or output. Supply UTF-8 Markdown. Bloodle uses a leading `# Heading` as the book title or falls back to `Untitled`. `--title` overrides it. Choose a new output path: Bloodle refuses to overwrite an existing file.

This first version makes a single English-language chapter. It supports lists, tables, code blocks and web links. Use absolute links: other files are not bundled. Raw HTML appears as text. Notes containing images are rejected until embedding is supported.

To read the book on Kindle, upload the EPUB to [Send to Kindle](https://www.amazon.com/sendtokindle). Direct delivery and article URL conversion are planned.
