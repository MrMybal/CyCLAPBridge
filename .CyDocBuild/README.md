# Manual generation

The C++ build consumes the checked-in `../Documentation/` export. It does not run Node.js or download a documentation toolchain.

With Node.js 22+ and npm, from this directory:

```sh
npm ci --ignore-scripts --legacy-peer-deps
npm run build
npm run check
```

Both CyDoc commands generate the export. Edit `manual/en` first and update the complete `manual/fr` translation with matching IDs, explicit anchors and revision numbers. `notices.mjs` copies notices after generation; do not edit generated bundles or manifests. Open `../Documentation/Documentation.html` directly to inspect navigation, search and both languages.

`vendor/cydoc-0.2.0.tgz` was built from CyDoc commit `9837f815cdaa67e3206f68e15d04f4700f040dbf` and archived with `npm pack --ignore-scripts` after `npm run build`. Its SHA-256 is `51ed2a5df1290a50ac8ec21db454637ebdea8c2225cb90376d19431580431628`. This MIT package is separate generation tooling, not an audio runtime or an unrelated npm package. The lockfile pins its dependencies; the optional Three.js peer is unused.

The manual uses the image and graph readers. Static diagrams compile into SVG. Preserve page and anchor IDs used by Studio’s F1 help and by links between pages. Keep the traversal fields `previous` and `next` aligned across the two languages.

Keep working notes in ignored `internal/`, outside the human pages. Do not add audit logs, verification histories or agent instructions to the manual. Application compilation is documented in the root README.

## GitHub Pages publication

`npm run site` regenerates/checks the manual locally and prepares a fresh static
site under the ignored `build/` directory. `build/pages-site-root.txt` records
that output directory. The site contains the existing CyDoc reader, its complete
DocData assets/notices, an identical index.html entry and .nojekyll. The source
workspace and separate agent guide are outside this publication.

The Pages source is the root of the `codex/pages` branch. Publish only the
prepared site files to that branch, keeping its history. GitHub performs the
Pages deployment; the application is not compiled by this deployment. Confirm
repository visibility and Pages availability before activating the site.
