# Métro Paris

> **Test version.** The Guition simulator has been tested with real PRIM departures, but this version has not been installed on a physical screen. Traffic messages are not included.

An independent Tessera tile intended to reproduce an RATP next-metro panel: white header, line and destination, amber clock and large next passages on black, with the official traffic notice below.

## Set up

1. In Tessera, open **Plugins**, choose **Add with a link**, and enter `https://github.com/anwarn03/tessera-metro-paris`.
2. Choose **Métro Paris** (Test), select your screen and install. Tessera builds the screen firmware; make a backup first.
3. Enter the PRIM API token in the plugin's shared setup. Tessera keeps it in its private secrets store; it is not written to ESPHome YAML or sent to the ESP32.
4. In Layout, add a **Panneau métro** tile. Choose a line, type at least two letters to search for a station, then optionally search for a direction. Choose 1–4 departures.
5. For Daumesnil, add separate tiles for line 6 towards Nation and Charles de Gaulle–Étoile, and line 8 towards Balard and Créteil–Pointe du Lac. Leaving direction empty mixes the next departures of both directions rather than showing two per direction.

## Good to know

- PRIM's next-passage source is refreshed once per minute. This prototype asks every three minutes per distinct stop and line; same-URL requests are shared by Tessera. Two lines consume about 960 requests per day if continuously active, leaving only a small margin of the default 1,000/day, and other usage shares that quota. Departures may be up to three minutes old.
- This version does not show traffic alerts.
- The station search uses IDFM's public rail-stations dataset. Its coverage and every line/station combination have not been verified. The first test used Daumesnil with lines 6 and 8.
- The official documentation confirms that platform identifiers are direction-specific. The plugin defaults to Daumesnil’s stop-area identifier, which is intended to return both directions; validate returned destinations after adding the real API token.
