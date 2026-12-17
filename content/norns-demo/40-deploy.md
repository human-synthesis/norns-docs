---
title: Deploy
description: The Workers + D1 configuration and the commands that apply migrations and deploy.
---

`wrangler.toml`:

```toml
name = "norns-demo"
main = ".svelte-kit/cloudflare/_worker.js"
compatibility_date = "2026-04-01"
compatibility_flags = ["nodejs_als", "nodejs_compat"]

routes = [
	{ pattern = "norns-demo.humansynthesis.ai", custom_domain = true }
]

[assets]
directory = ".svelte-kit/cloudflare"
binding = "ASSETS"

[observability]
enabled = true

[[d1_databases]]
binding = "DB"
database_name = "norns-demo-notes"
database_id = "<output of wrangler d1 create>"
migrations_dir = "migrations/notes"
```

Deploys are run by hand, with a logged-in wrangler:

```sh
bun run db:migrate:remote
bun run deploy           # bun run build && wrangler deploy
```

The general recipe is on the [Cloudflare Workers](/norns/deploy/cloudflare) page.
