MEHFIL - BACKGROUND ASSETS
All images are text-free. Build text, forms, buttons, polls, balances and popups in HTML/CSS/JS on top.

backgrounds/  (PNG, exported at 2x for retina)
  login-cover-desktop-no-text.png     Sky + torn paper + photo collage, for the left half of the login page
  login-cover-mobile-no-text.png      Same, cropped for phones
  login-cover-paper-only.png          Just the torn sky/denim paper, no collage
  login-collage-layer-transparent.png Just the collage (transparent) - position it over the paper layer
  app-background-classic-desktop.png  Sky header + torn edge + denim body (1440x900 @2x)
  app-background-classic-mobile.png   Same for phones (390x844 @2x)
  app-background-chat-desktop.png     Plain denim for the chat version (1440x900 @2x)

textures/     Tileable/cover-fit paper and watercolour textures (JPEG)
cutouts/      Transparent PNG stickers: dahlia, espresso cup, frangipani
photos/       The five sample photos used in the polaroids and film strip

Hand-written/decorative text in the design (fonts): Abril Fatface (headings), MonteCarlo (script taglines),
Reenie Beanie (polaroid captions), Figtree (body). All are Google Fonts.

Suggested CSS:
  body { background: #376596 url(backgrounds/app-background-classic-desktop.png) top center / cover no-repeat; }
  @media (max-width:800px){ body { background-image: url(backgrounds/app-background-classic-mobile.png); } }
