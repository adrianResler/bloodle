# Bloodle

Turn a web article or Markdown note into an EPUB on your own machine. Bloodle is a command-line tool written in [Blood](https://blood-lang.org/). Markdown works offline. Web articles are fetched directly, with no conversion service or account.

## Build

Install Blood 0.0.26. URL conversion uses `curl` and a small C bridge to the system HTML parser, libxml2.

- Apple Silicon macOS 15+: install Xcode Command Line Tools and run `export CPATH="$(xcrun --show-sdk-path)/usr/include/libxml2"` before building or testing.
- Linux: install Clang 16+, curl and the libxml2 development headers (`libxml2-dev` on Debian).

From this directory:

```sh
blood check
blood test
blood build -o bloodle
```

## Convert an article

```sh
./bloodle convert 'https://lucumr.pocoo.org/2026/12/27/endings-and-beginnings/' -o article.epub
```

Use a public HTTP or HTTPS link to a UTF-8 HTML page. Bloodle looks for an article or main region, then falls back to the area around the headline or the page body. It keeps web links, adds second-level headings to the table of contents and includes a link to the original. Author and publication date come from page metadata when available.

Extraction is best effort. Bloodle doesn't run JavaScript, use browser logins or download images. Images become their alt text. Only share the resulting EPUB if the source URL, including any query parameters, is safe to share.

## Convert a note

```sh
./bloodle convert README.md -o guide.epub
printf 'One **small** note.\n' | ./bloodle convert - -o note.epub --title 'Weekend reading'
```

Use `-` for standard input or output. Supply UTF-8 Markdown. Bloodle uses a leading `# Heading` as the book title or falls back to `Untitled`. `--title` overrides it. Choose a new output path: Bloodle refuses to overwrite an existing file.

This first version makes a single English-language chapter. It supports lists, tables, code blocks and web links. Use absolute links: other files are not bundled. Raw HTML appears as text. Notes containing images are rejected until embedding is supported.

To read the book on Kindle, upload the EPUB to [Send to Kindle](https://www.amazon.com/sendtokindle). Direct delivery is planned.
