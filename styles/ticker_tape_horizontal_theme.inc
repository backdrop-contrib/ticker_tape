<?php
/**
 * @file
 * Preprocess for the Horizontal Ticker Tape style.
 */

/**
 * Implements template_preprocess_HOOK() for the ticker tape style.
 *
 * Adds the style's settings (height, duration, padding, flex direction) as
 * inline CSS scoped to this view and display, so a change to the settings
 * shows on the next page load and several tickers on one site keep their own
 * settings.
 *
 * Until 1.x-1.0.3 the settings were written to public://tickertape.css on
 * every render and added as a file. With CSS aggregation on, Backdrop reused
 * the old aggregate and browsers their cached copy, so a saved change did
 * not appear until all caches were cleared; and every ticker shared one file.
 *
 * @param array $variables
 *   The template variables, with 'view'.
 */
function template_preprocess_ticker_tape_horizontal_plugin_style(array &$variables) {
  template_preprocess_views_view_unformatted($variables);

  $view = $variables['view'];
  $options = $view->style_plugin->options;

  $directions = array(
    0 => 'row',
    1 => 'column',
    2 => 'row-reverse',
    3 => 'column-reverse',
  );
  $direction = isset($directions[$options['ticker_flex_direction']]) ? $directions[$options['ticker_flex_direction']] : 'row';

  // Views puts the raw machine names on the wrapper (view-id-my_view,
  // view-display-id-block_1; see template_preprocess_views_view()), so they
  // must not go through backdrop_clean_css_identifier(), which turns "_" into
  // "-" and so never matches. Machine names are [a-z0-9_]; strip anything else.
  $scope = '.view-id-' . preg_replace('/[^a-zA-Z0-9_-]/', '', $view->name) . '.view-display-id-' . preg_replace('/[^a-zA-Z0-9_-]/', '', $view->current_display);
  $css = $scope . '{overflow:hidden}';
  $css .= $scope . ' .ticker-wrap{height:' . ticker_tape_css_value($options['ticker_height'], 'auto') . '}';
  $css .= $scope . ' .ticker{animation-duration:' . max(1, (int) $options['ticker_duration']) . 's}';
  // Each item is one element carrying both .ticker__item and .views-row, so
  // the item padding and flex direction go on .ticker__item, and the field
  // padding on its children (the fields). Before 1.x-1.0.4 the field rule was
  // ".ticker .views-row", which out-ranked ".ticker__item" on the same
  // element, so "Padding between items" never applied.
  $css .= $scope . ' .ticker .ticker__item{padding:' . ticker_tape_css_value($options['ticker_padding_item'], '0') . ';flex-direction:' . $direction . '}';
  $css .= $scope . ' .ticker .ticker__item > *{padding:' . ticker_tape_css_value($options['ticker_padding_field'], '0') . '}';

  backdrop_add_css(backdrop_get_path('module', 'ticker_tape') . '/css/ticker_tape.css');
  backdrop_add_css($css, array('type' => 'inline'));

  // A steady speed in pixels per second: the script works out the duration
  // from the width; the duration above stays as the no-JavaScript fallback.
  $speed = isset($options['ticker_speed']) ? (int) $options['ticker_speed'] : 0;
  $variables['wrap_attributes'] = array('class' => array('ticker-wrap'));
  if ($speed > 0) {
    $variables['wrap_attributes']['data-ticker-speed'] = $speed;
    backdrop_add_js(backdrop_get_path('module', 'ticker_tape') . '/js/ticker_tape.js');
  }
}

/**
 * A setting as a safe CSS value: lengths and keywords only.
 *
 * The value goes inside a style element, so anything that could end the
 * declaration or the element (; { } < > quotes) must never reach it.
 *
 * @param string $value
 *   The setting, e.g. "0 2em" or "150px".
 * @param string $default
 *   Used when the setting holds anything else.
 *
 * @return string
 *   The value, or the default.
 */
function ticker_tape_css_value($value, $default) {
  $value = trim((string) $value);
  return preg_match('/^[a-zA-Z0-9.%\s-]{1,60}$/', $value) ? $value : $default;
}
