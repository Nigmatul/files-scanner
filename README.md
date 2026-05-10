# Yadro Media Scanner

C++ application for Linux that periodically scans a directory for files with configured extensions and publishes the result as JSON.

By default, the scanner uses the user home directory as the scan root, writes JSON to `~/.media_files`, and runs every 10 seconds.

## Dependencies

Ubuntu 22.04:

```bash
sudo apt update
sudo apt install -y build-essential cmake nlohmann-json3-dev
```

## Build

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

The executable will be created at:

```bash
build/media_scanner
```

## Run

With default settings:

```bash
./build/media_scanner
```

With a config file:

```bash
cp config.json.example config.json
# edit paths in config.json
./build/media_scanner config.json
```

Stop with `Ctrl+C` or `SIGTERM`.

## Config format

```json
{
  "scan_path": "/home/user",
  "output_file": "/home/user/.media_files",
  "interval_ms": 10000,
  "extensions": {
    "audio": [".mp3", ".wav"],
    "video": [".mp4", ".mkv"],
    "images": [".jpg", ".png"]
  }
}
```

All fields are optional. If a field is omitted, the built-in default value is used.

Extensions are normalized before use: `jpg` becomes `.jpg`, and `.JPG` becomes `.jpg`.

## Output format

The scanner writes relative paths from the scan root:

```json
{
  "audio": ["Music/song.mp3"],
  "images": ["Pictures/photo.png"],
  "video": []
}
```
