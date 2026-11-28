<?php
/**
 * @file
 * Contains the ticker_tape_horizontal style plugin.
 */

class ticker_tape_horizontal_plugin_style extends views_plugin_style {

  /**
   * Set default options.
   */
  function option_definition() {
    $options = parent::option_definition();
    $options['ticker_padding_item'] = array('default' => "0em 2em");
    $options['ticker_padding_field'] = array('default' => "0em 1em");
    $options['ticker_duration'] = array('default' => 30);
    // Pixels per second; 0 = use the duration above.
    $options['ticker_speed'] = array('default' => 0);
    $options['ticker_height'] = array('default' => "150px");
    $options['ticker_flex_direction'] = array('default' => 0);

    return $options;
  }

  /**
   * Render the given style.
   */
  function options_form(&$form, &$form_state) {
    parent::options_form($form, $form_state);
    $form['layout_info'] = array(
      '#markup' => '<h4>' . t('Layout tips') . '</h4><p>' . t('Change the settings below to customize the display without having to create your own CSS files.') . '</p>',
    );
    $form['ticker_padding_item'] = array(
      '#type' => 'textfield',
      '#title' => t('CSS Padding between items.'),
      '#size' => 25,
      '#maxlength' => 25,
      '#default_value' => $this->options['ticker_padding_item'],
      '#description' => t('Enter the required padding around each data item.  Can be em, px, rem etc...'),
    );
    $form['ticker_padding_field'] = array(
      '#type' => 'textfield',
      '#title' => t('CSS Padding between fields.'),
      '#size' => 25,
      '#maxlength' => 25,
      '#default_value' => $this->options['ticker_padding_field'],
      '#description' => t('Enter the required padding around each field.  Can be em, px, rem etc...'),
    );
    $form['ticker_height'] = array(
      '#type' => 'textfield',
      '#title' => t('CSS Height of the wrapper.'),
      '#size' => 25,
      '#maxlength' => 25,
      '#default_value' => $this->options['ticker_height'],
      '#description' => t('Enter the required height of the ticker tape.  Can be em, px, rem etc...'),
    );
    $form['ticker_duration'] = array(
      '#type' => 'number',
      '#title' => t('Duration in seconds.'),
      '#size' => 20,
      '#maxlength' => 4,
      '#min' => 1,
      '#max' => 9999,
      '#default_value' => $this->options['ticker_duration'],
      '#description' => t('The ticker tape will take this many seconds to complete one full loop.  The longer the Ticker is, the faster it will scroll. Ignored when a speed is set below, except for visitors without JavaScript.'),
    );
    $form['ticker_speed'] = array(
      '#type' => 'number',
      '#title' => t('Speed in pixels per second.'),
      '#min' => 0,
      '#max' => 2000,
      '#step' => 1,
      '#default_value' => $this->options['ticker_speed'],
      '#description' => t('When set, this overrides the duration in seconds. Scroll at this steady speed however long the ticker is, e.g. 100. The duration is worked out in the browser from the width of the ticker, and again when the window is resized. 0 uses the duration in seconds instead.'),
    );
    $form['ticker_flex_direction'] = array(
      '#type' => 'radios',
      '#title' => t('Flex Direction'),
      '#options' => array(
        0 => 'row',
        1 => 'column',
        2 => 'row-reverse',
        3 => 'column-reverse',
      ),
      '#size' => 60,
      '#default_value' => $this->options['ticker_flex_direction'],
      '#description' => t('Change how multiple fields are displayed via CSS flex-direction.'),
      '#multiple' => FALSE,
      '#tree' => TRUE,
    );
  }
}
