# ESP32 Flash Lab

A browser-based lab for teaching ESP32. Students plug in a board, click a lesson, and flash it from Chrome or Edge. No Arduino IDE is needed on student computers.

deployed at: [https://asitos.github.io/esp32-flash-lab/]

## Project layout

```
esp32-flash-lab/
├── .github/workflows/deploy.yml   # Auto-build and deploy to GitHub Pages
├── scripts/build.sh               # Compiles lessons and merges firmware
├── src/
│   ├── blink/blink.ino            # Lesson 1
│   └── wifi-portal/wifi-portal.ino  # Lesson 2
└── site/                          # This folder is what gets published
    ├── index.html
    ├── manifest-blink.json
    ├── manifest-wifi-portal.json
    └── firmware/                  # Created by build.sh
```

## Adding a lesson

1. Create `src/<name>/<name>.ino`.
2. Add `<name>` to the `LESSONS` list in `scripts/build.sh`.
3. Copy `site/manifest-blink.json` to `site/manifest-<name>.json` and change `name` and `path`.
4. Add a lesson card in `site/index.html` with `<esp-web-install-button manifest="manifest-<name>.json">`.

## Deploy option A: GitHub Pages with automatic builds (recommended)

Every push to `main` compiles the firmware and publishes the site. Teachers only need to edit code and push.

**One-time setup**

1. Create a GitHub account if you don't have one.
2. Create a new repository (for example `esp32-flash-lab`). Make it **public**, since free GitHub Pages requires it.
3. Upload this folder to the repository:
   ```bash
   cd esp32-flash-lab
   git init
   git add .
   git commit -m "Initial flash lab"
   git branch -M main
   git remote add origin https://github.com/<your-username>/esp32-flash-lab.git
   git push -u origin main
   ```
4. In the repository on GitHub, go to **Settings > Pages**.
5. Under **Build and deployment**, set **Source** to **GitHub Actions**.
6. Go to the **Actions** tab. The "Build and deploy Flash Lab" workflow starts automatically. Wait for the green check (about 3 to 5 minutes the first time).
7. Your site is live at:
   ```
   https://<your-username>.github.io/esp32-flash-lab/
   ```

**Updating later:** edit the files, then run `git add . && git commit -m "update" && git push`. The site rebuilds automatically.

## Deploy option B: Netlify Drop (no Git needed)

Use this if you prefer not to use GitHub. You build the firmware on your own computer first.

1. Install the tools:
   - Arduino IDE 2.x, or `arduino-cli`, with the ESP32 board package (`esp32:esp32`).
   - Python 3, then `pip install esptool`.
2. Build the firmware. On macOS or Linux, from the project folder:
   ```bash
   bash scripts/build.sh
   ```
   On Windows, run it in Git Bash or WSL.
3. Go to https://app.netlify.com/drop and sign in (free).
4. Drag the **`site`** folder onto the page.
5. Netlify gives you an HTTPS link. Share that link with students. Optionally rename it under **Site configuration > Change site name**.

To update, rebuild and drag the `site` folder again.

## Deploy option C: Local test (no internet needed)

Use this to check the lab before sharing it. Students in the same room can also use it over the school network.

```bash
cd esp32-flash-lab/site
python3 -m http.server 8000
```

Open `http://localhost:8000` in Chrome or Edge on the same computer.

**Note:** `localhost` works for flashing. Other devices on the network will see the page but **cannot flash** unless the site is served over HTTPS. Use Option A or B for classroom-wide access.

## Deploy option D: School server

Any web server works, as long as:
- It serves the `site` folder over **HTTPS**. Web Serial will not work on plain `http://` (other than localhost).
- The `.bin` files under `firmware/` are served with normal static file access.

Copy the contents of `site/` to the web root or a subfolder, then check that `https://your-school-site/.../manifest-blink.json` opens in a browser.

## Building firmware manually

`scripts/build.sh` needs `arduino-cli` and `esptool`.

```bash
arduino-cli core install esp32:esp32
pip install esptool
bash scripts/build.sh
```

Set a different board with `FQBN`, for example `FQBN=esp32:esp32:esp32s3 bash scripts/build.sh`. Use the board's name from `arduino-cli board listall`.

Output: `site/firmware/blink.bin` and `site/firmware/wifi-portal.bin`. These are complete images, so students only need to write them to offset `0x0`.

## Troubleshooting

| Problem | Fix |
|---|---|
| No port in the flash popup | Use a data cable. Install the CP210x or CH340 driver. |
| "Failed to connect" | Hold BOOT, tap EN/RST, release BOOT, retry. |
| Flash button missing | Use Chrome or Edge, on HTTPS or localhost. |
| GitHub Actions build fails | Open the Actions log. Usually a missing lesson folder or a typo in `LESSONS`. |
| Wi-Fi portal does not show `ESP32-Setup` | Press RST. Check Serial Monitor at 115200 baud. |
