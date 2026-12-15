---
title: Icons
description: Iconify through @iconify/svelte, with Lucide names; register the icons you use, then use <Icon> anywhere.
---

The icons the components use themselves are built in. Your own have to be registered: the library never fetches icons over the network, and an icon that is not registered shows an empty box and a warning in dev.

Collect the icons your source names into one small file. The full collection is about 88 KB gzip.

```sh
bun node_modules/@human-synthesis/norns-ui/src/tools/icons.mjs src/lib/icons.json src
```

Register it in the root layout, so it works on the server and in the browser:

```civet
// src/routes/+layout.c
import { addCollection } from '@iconify/svelte'
import icons from '$lib/icons.json'
addCollection icons
```

Run the command again after adding an icon, and with `--check` in CI. It finds names written out in full, not names built from parts.

Then:

```pug
Icon(name="lucide:check" size="size-5")
Btn(icon="lucide:save") Save
Banner(variant="info" icon="lucide:info") No notes yet
```

`name` is Iconify's `<set>:<name>`; `size` is any Tailwind size utility (default `size-4`); `flip` and `rotate` are supported.

To use another set, install its JSON package (for example `@iconify-json/heroicons`) and `addCollection` it the same way. Components that take an `icon` prop (`Btn`, `Banner`, `Chip`, `Dropdown` items, `Timeline` items, ...) accept any registered icon name.
