import type { APIRoute } from 'astro';

export const GET: APIRoute = () => {
  const site = import.meta.env.SITE;

  return new Response([
    'User-agent: *',
    'Allow: /',
    ...(site ? [`Sitemap: ${new URL("sitemap-index.xml", site).href}`] : [])
  ].join('\n'));
};
