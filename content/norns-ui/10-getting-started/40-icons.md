---
title: Icons
description: Lucide icons as inline SVG; a Vite plugin builds in the ones you use.
---

Icons have [Lucide](https://lucide.dev) names and are drawn as inline SVG. Add the Vite plugin and every icon your source names is built in, and only those; nothing is fetched by a visitor's browser:

```js
// vite.config.js
import { nornsIcons } from '@human-synthesis/norns-ui/vite';

export default defineConfig({ plugins: [nornsIcons(), /* … */] });
```

```pug
Icon(name="lucide:check" size="size-5")
Btn(icon="lucide:save") Save
```

The plugin finds names written out in full (`lucide:check`), not names built from parts. Names that only exist at run time, for instance in a database, go in a list: `nornsIcons({ safelist: ['lucide:tag'] })`. For another icon set, install its JSON package and name it: `nornsIcons({ sets: ['lucide', 'heroicons'] })` with `@iconify-json/heroicons`.

A name that no set has shows an empty box, with a warning in the build and in dev. Without the plugin, register a collection yourself: `addCollection(json)` from `@human-synthesis/norns-ui/icons`.

`size` is any Tailwind size utility (default `size-4`); `flip` and `rotate` (degrees) are supported.
