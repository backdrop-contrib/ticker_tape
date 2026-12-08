# Changelog

## 1.x-1.0.5 (unreleased)

### Fixed
- Settings (duration, height, padding) had no effect on views or displays whose machine name contains an underscore, e.g. `block_1`, and with speed at 0 the ticker stood still. Regression in 1.x-1.0.4: the CSS selector turned `_` into `-`, but Views keeps the raw names in its classes.
- The ticker now has a default duration of 30 seconds, so it keeps scrolling even if its settings fail to apply.

## 1.x-1.0.4 (2026-11-28)

Git tag: `1.x-1.0.4`.

### Added
- Speed in pixels per second: a steady scroll whatever the length of the ticker; the duration is worked out in the browser (0 keeps the duration in seconds).

### Fixed
- Changes to a ticker's settings (speed, height, padding) now show on the next page load; before, they waited for a full cache clear when CSS aggregation was on.
- Each ticker keeps its own settings: the CSS is scoped to its view and display.
- "CSS Padding between items" now applies: the field padding rule used to override it.
- Settings are limited to plain CSS values (lengths and keywords).

### Removed
- public://tickertape.css is no longer written on every page view; update 1000 deletes it.
- The bundled PHP_CSS library (includes/class-php-css.php), no longer used.
