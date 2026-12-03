# Translating the sample texts of Flip Studio's video templates

Flip Studio is a video editor. Its Stock has ~2400 motion templates (YouTube/TikTok/Instagram kits: openers, lower
thirds, end screens, titles, quotes, social handles; and liquid VFX titles). Each template shows SAMPLE text that the
user later replaces with their own. Every user must see these sample texts in their own language.

Input: `unique.json` in this folder: a JSON list of 3041 source strings (mostly English, some Spanish, a few Korean).
Output: one JSON object `{ "<source string exactly as given>": "<translation>" }` with EVERY source string as a key,
written with Python (`json.dump(..., ensure_ascii=False, indent=0)`, `open(..., "w", encoding="utf-8", newline="")`).

Rules:
- Natural, idiomatic, SHORT sample text, as a native motion designer would write it for that market (it must fit the
  same box: keep it about as long as the source; prefer the shorter natural wording).
- Keep the CASE style (ALL CAPS stays all caps, Title Case stays title-like, lowercase stays lowercase) and keep line
  breaks (\n) in the same places, and leading/trailing punctuation, # and @.
- Calls to action in the platform's usual local wording (SUBSCRIBE, LIKE, SHARE, FOLLOW, NEW VIDEO, WATCH NEXT,
  THANKS FOR WATCHING, SWIPE UP, LINK IN BIO, TURN ON NOTIFICATIONS ...): use what creators in that language
  actually use on YouTube/TikTok/Instagram.
- Placeholders: "YOUR TITLE", "Your Name", "@yourname", "yoursite.com", "Channel Name", "lorem ipsum ..." become the
  local placeholder ("@tunombre", "tusitio.com" for Spanish; translate the meaning for others, keeping @ and .com).
  Lorem ipsum filler becomes a short neutral sentence in the language of similar length.
- DO NOT translate: personal names (Lorraine Porter, KAREN BRAVO, 넬리 로페스 -> transliterate only if the script makes
  it unreadable? no: keep names as they are), brand names (YouTube, Instagram, TikTok, Facebook, X, Twitter, WhatsApp,
  Spotify, Flip Studio), numbers, times, dates written in digits, coordinates, version numbers, emoji, symbols.
  For a string that is only a name / number / brand / handle with a real-looking name, return it unchanged.
- Strings that are fragments of a sentence split across several text boxes ("for.  Thanks for the", "to Subscribe",
  "Your") : translate the fragment sensibly on its own (short, keep it plausible).
- Strings already in the target language: keep them (fix only an obvious typo or a missing accent).
- Job titles in lower thirds (Marketing Director, News Anchor...): the local job title.
- Spanish strings that are sample text: translate them too (they are the source for the other languages).
- Single words used as big display titles (YOUNG, BLACK, RELAX, MONDAY): translate the word.
- Keep it family-friendly and neutral.

Work in chunks (e.g. 300 strings at a time) with Python, appending to the result dict, so nothing is lost; at the
end verify: same number of keys as unique.json, no empty values, every key present. Report only: the output file
name, the key count, and anything you were unsure about (max 10 lines).
