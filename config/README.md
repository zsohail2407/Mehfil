# config

The Google API keys go in `config/keys.txt`. That file is in `.gitignore`, so it never gets pushed. We only need one Google Cloud project, so we share the same keys, but each of us makes the file on our own laptop and we send the keys to each other privately (not through GitHub).

Make `config/keys.txt` with these four lines:

```
GOOGLE_SERVER_KEY=your-server-key
GOOGLE_BROWSER_KEY=your-browser-key
GOOGLE_MAP_ID=your-map-id
ADMIN_KEY=your-admin-key
```

We use two keys on purpose:

- The server key is only used by the C++ server, for Places, Geocoding and Routes. It never leaves the server. In Google Cloud, restrict it to those three APIs.
- The browser key is only for showing the map (Maps JavaScript API). Anyone can see a browser key, so in Google Cloud we restrict it to our site's address (localhost:8080 for now) and to the Maps JavaScript API only.
- The map ID comes from the map style we make in Google Cloud (Map Styles), which is how the map gets our own colours.

The admin key is a password we make up ourselves, for the admin page. Write it with no spaces, and restart the server after changing it. Without it, nobody can open the admin page.

If `keys.txt` is missing or the keys don't work, Mehfil still runs in offline mode, using our own Lahore graph for travel times and the SVG map.
