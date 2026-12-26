# Sam Smith’s portfolio

Built with Astro, adapted from [Twoism](https://github.com/esafev/twoism).

Run these commands from the webpage directory.

```sh
npm ci
npm run dev
npm run build
```

The production build goes to `dist/`. Set `SITE_URL` to the deployed site’s absolute URL to generate a sitemap.

Edit links in `src/consts.ts` and portfolio content in `src/content/`. The intro and project cards load visuals from `public/`. Keep each raylib HTML file alongside its matching JavaScript and WebAssembly files. Provide `public/resume.pdf` separately for deployment because Git ignores it.

The image tools use Bun. Run `bun run portrait:create photo.jpg` on macOS to regenerate portraits, or `bun run image:dither photo.jpg` to process another image.
