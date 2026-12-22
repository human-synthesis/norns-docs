# norns-docs — agent guide

The documentation site for the Norns platform, itself a Norns app. Content is markdown under `content/`; the app renders it through the `docs` feature folder in `src/lib/norns/docs/`.

## Layout

```
content/<package>/NN-section/NN-page.md    docs pages; frontmatter title + description
content/<package>/index.md                 package landing page
scripts/gen-reference.mjs                  writes content/norns-ui/30-reference/10-components.md (gitignored)
src/lib/norns/docs/server/repo.js          content source (import.meta.glob over content/**/*.md), nav tree, search index, llms.txt
src/lib/norns/docs/server/markdown.js      marked + shiki renderer
src/lib/norns/docs/server/service.c        page rendering, prev/next
src/lib/norns/docs/server/public.c         the facade routes import
src/routes/[package]/[...slug]/            page route; md/[package]/[...slug] is the Markdown twin
```

Routes import only the facade (`docs(container)`); the one exception is `allEntries()` from `repo.js`, used for prerender entries. Keep it that way: the CMS phase replaces `repo.js` with a database-backed repo and nothing else should notice.

## Editing content

- Add or edit files under `content/`. `NN-` prefixes order pages; `index.md` is the folder's page. Links are site-absolute (`/norns/runtime/container`).
- Document only what the package source does. When in doubt, read the package in the workspace (`../norns/packages/norns`, `../norns-core/packages/norns-core`, `../norns-ui`, `../norns-tron`) before writing.
- Do not hand-edit the generated component reference; fix the `.d.ts` shim in norns-ui.

## Commands

```sh
bun run dev              # gen-reference, then norns dev at http://localhost:5173
bun run lint             # norns lint — Civet / Pug pitfall scan
bun run check            # norns check — preprocess + compile every .n / .c
bun run build            # gen-reference, then full prerender
bunx norns diag <file>            # JS that Civet emits for a .c / .n script
bunx norns diag --template <f.n>  # Svelte source the compiler sees after Pug / Civet / auto-import
```

Deploys and pushes are user-gated: never push or run `wrangler deploy` without an explicit go-ahead in the current conversation.

## Only here

- **Everything is prerendered.** A route that reads request state at runtime will not work in production; the Worker only serves misses.
- `repo.js` and `markdown.js` are JavaScript on purpose.
- The build also reports broken internal links (as warnings, until `handleHttpError` is set to `'fail'`).
- Check through dev: `curl -s localhost:5173/norns/runtime/container | head`, and `/md/…`, `/llms.txt`, `/search.json`.

## Working with norns (Civet + Pug + Svelte 5)

`.c` is Civet, `.n` is a Pug template plus a Civet `<script>`. **When Civet does not parse something, write that file in `.js`**; do not fight the parser.

**Look things up instead of reading files:**

```sh
bunx norns map [feature]     # what each feature offers, every route and who may use it
bunx norns ui [Component]    # props and an example
bunx norns diag <file>       # the JS Civet makes of it; --template for the Svelte markup of a .n
bunx norns review [commit]   # permissions, routes, SQL and public functions this change touches
bunx norns new resource|route|feature …   # writes the files in the right shape; `--help` lists the options
bunx norns security          # policy breaches, risky changes, vulnerable dependencies
bunx norns verify            # lint, check, tests, build, security; prints only what fails; --changed is the fast round
```

**Syntax.** `x := 1` is const, `x .= 1` is let: `$state` you reassign needs `.=`. In Pug: `attr!="{expr}"`, text `{expr}`, `+if('a')` / `+elseif('b')` / `+else`, `+each('rows as row (row.id)')`, `+snippet('name', arg)`, `| {@render name(x)}`, `| {@html x}`. One element per line; a parse error shows on the line after the mistake. `norns lint` explains the other known traps when you hit one.

**What no tool tells you:**

- `raw: any` alone on a line is not a declaration: write `raw .= null` or `let raw: any = null`.
- `x = y if (a)[k]` calls `y`; name the condition first.
- A layout `load` does not protect form actions: SvelteKit runs `?/action` first. Use `can:` on the action or route.
- `page.actions` handlers get `{ input, container, event, user }`; route parameters are in `event.params`.
- `+page.server.c` actions take `formData`; JSON from `fetch` goes to a `+server.c` route.
- norns-ui `Tabs` renders only the active panel: fields on the others are not submitted. For a form, toggle `hidden` on your own panels.
- Bindings and secrets on Cloudflare: `import { env } from 'cloudflare:workers'`. Anything that resolves `db` is bound with `app.bind`, never `single`.
- There is no `svelte.config.js`: options go flat into `sveltekit(nornsConfig({ … }))` in `vite.config.js`. Never set `server.allowedHosts: true`: name the proxy's hosts in `NORNS_ALLOWED_HOSTS` (`.env.local`).
- **Who may use it is part of the definition.** With `boot({ strict: true })` every `route()`, `page.load` and action needs `can: '…'` or `public: true`, or it answers 500 and `norns lint` fails. `public: true` is a decision: do not add it to silence the rule. Rows that belong to a user: `resource(…, { owner: 'user_id' })`, opened with `notes(container, user.id)`.
- A place that breaks a rule on purpose says why, on the line above: `// norns-allow <rule>: reason` (`//-` in Pug).
- Sign-in, sign-up and other forms open to everyone take `limit: { max: 5, per: 60 }`. A failed form gets back `values` without passwords, tokens and files.
- `svelte-check` does not read `.n` or `.c`; `norns check` does.
- No ORM in apps, Drizzle included: hand-written SQL in `repo.c`, or `resource()`. Why: `resource()` already covers CRUD; SQL stays in one place; the schema has one source, the SQL files `norns migrate` runs; and `and` / `or` / `not` are Civet operators, so `import { and } from 'drizzle-orm'` does not parse. The `norns` drivers still support Drizzle for other projects.
- No `bcrypt` / `argon2` / `Bun.password` (`node:crypto` scrypt).
- `podman-compose restart` keeps old environment variables: `up -d --force-recreate <service>`.

**Done means:** `norns verify` passes, and you requested the changed route through `bun run dev` with `curl`, POST actions included (`-H 'Origin: http://localhost:5173' -H 'Accept: text/html'`).
