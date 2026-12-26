import { defineConfig } from "astro/config";

import sitemap from "@astrojs/sitemap";
import mdx from "@astrojs/mdx";

const site = process.env.SITE_URL;

export default defineConfig({
  site,
  base: process.env.SITE_BASE,
  integrations: site ? [sitemap(), mdx()] : [mdx()],
  markdown: {
    shikiConfig: { theme: "css-variables" }
  }
});
