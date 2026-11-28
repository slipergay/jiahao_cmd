# jiahao_cmd

A fake "hacker terminal" written in PowerShell + C++, made entirely for fun and for pranking friends.

> **Disclaimer:** This project is a joke. It does not hack anything, does not steal data, and does not damage your system. It only prints ASCII art, swaps the wallpaper, and flashes the console. Use it on your own machine and on friends who can take a joke.

---

## What it does

| Command | Description |
|---|---|
| `help` | Print the list of available commands |
| `dirs` | Fake a full-disk scan with a wall of hardcoded output |
| `load` | Animated fake "loading" bar |
| `rain` | Matrix-style digital rain in the console |
| `cowsay` | A cow says something |
| `insult` | A cat judges your command |
| `banner` | Pop up a big red window that stays on top |
| `mjflash` | Flash the console colors rapidly — **the loud one** |
| `hack` | Replace the current wallpaper with the bundled image |
| `back` | Restore the original wallpaper |
| `sudo` | Refuse politely |
| `quit` | Exit |

Everything runs in the console. Nothing is uploaded, deleted, or modified permanently except the wallpaper, and that is reversible with `back`.

---

## Requirements

- Windows 10 / 11
- PowerShell 5.1 or later (built in)
- No third-party dependencies

---

## Installation

Clone the repository:

```powershell
git clone https://github.com/<your-username>/jiahao_cmd.git
cd jiahao_cmd
```

Or just download `jiahao.zip` from the **Releases** page and unzip it.

---

## Usage

1. Unzip everything into **one folder** (keep `wallpaper.jpg` and `bigface.ps1` next to the executable — `hack` and `banner` will not work without them).
2. **Avoid Chinese characters in the path.** Something like `C:\temp\jiahao_cmd` is safe; a desktop folder named with Chinese characters may break the script.
3. Run it:

```powershell
powershell -ExecutionPolicy Bypass -File .\jiahao.ps1
```

4. Type `help` and pick a command. Press `Esc` to leave `rain`, `dirs`, or `mjflash`.

---

## ⚠️ Photosensitivity warning

`mjflash` flashes the entire console at high frequency. **Do not use it if you are photosensitive or have epilepsy.** Even for everyone else, please do not run it on a projector or in a crowded classroom — a real user tested it and reported *"opened it and closed it immediately, my eyes could not take it."*

---

## How the wallpaper swap works

`hack` copies `wallpaper.jpg` next to the executable and sets it via `SystemParametersInfoA(SPI_SETDESKWALLPAPER)`. Before doing that, it saves your original wallpaper path into:

```
HKCU\Software\MyWallpaperApp\OriginalWallpaper
```

`back` reads that value and restores it. Nothing else in the registry is touched.

---

## Project layout

```
jiahao_cmd/
├── jiahao.ps1        # main script
├── bigface.ps1       # the big red popup used by `banner`
├── wallpaper.jpg     # wallpaper used by `hack`
└── README.md
```

---

## FAQ

**Q: I double-clicked the file and Notepad opened.**
A: That is expected — `.ps1` files open in an editor by default. Run it from PowerShell instead (see *Usage*).

**Q: `hack` / `banner` does nothing.**
A: `wallpaper.jpg` or `bigface.ps1` is missing from the folder, or the path contains Chinese characters.

**Q: Is this a virus?**
A: No. The source is fully visible, there is no network access, no persistence, and no destructive command. Read it before running if you want to be sure.

---

## License

[MIT](./LICENSE) — do what you want, no warranty, no liability. If you prank someone and they get mad, that is between you and them.

---

Made for fun. 嘉豪 doesn't need sudo — 嘉豪 *is* root.
