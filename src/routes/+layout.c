import '../app.css'
import '$lib/icons'

// The whole site is static: every page and endpoint is rendered at build
// time into .svelte-kit/cloudflare and served as an asset.
export prerender := true
