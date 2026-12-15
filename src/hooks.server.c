// Boots the norns runtime and registers every feature module under
// src/lib/norns/*/server/module.c. The docs feature is the only one today;
// the CMS phase adds its own feature folders and this file stays as is.
features := import.meta.glob './lib/norns/*/server/module.c', { eager: true }

//
// Not `await boot`: a top-level await here leaves the built Cloudflare Worker
// unable to start ("Top-level await in module is unsettled"), so each hook
// waits instead.
booting := boot { features }

export handle := (input) =>
	app := await booting
	app.handle input

export handleError := (input) =>
	app := await booting
	app.handleError input
