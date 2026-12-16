# Thumbs Up

A Geometry Dash mod for [Geode](https://geode-sdk.org).

- Adds a thumbs up button to the bottom-right of the main menu.
- Clicking it shows a big thumbs up, the mod title, and the credits: **akaron99**.

## Building

1. Install the Geode SDK and set the `GEODE_SDK` environment variable to its path.
2. Run:
   ```
   cmake -B build -DCMAKE_BUILD_TYPE=Release
   cmake --build build
   ```
3. The built `.geode` file is placed in the build output. Drop it into the Geometry Dash `geode/mods` folder.

## Credits

- akaron99
