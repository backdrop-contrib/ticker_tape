/**
 * @file
 * Ticker Tape: a steady speed in pixels per second.
 *
 * CSS animations only take a total duration, so a long ticker scrolls faster
 * than a short one. Where the view sets a speed, each ticker carries it in
 * data-ticker-speed and this script sets the animation duration from the
 * distance travelled: the keyframes move .ticker by -100% of its own width,
 * so distance = the width of .ticker (its messages plus its right padding).
 * Recalculated when the window is resized and when web fonts finish loading,
 * as both change that width. Without JavaScript the duration in seconds from
 * the view settings still applies.
 */
(function ($) {

  'use strict';

  /**
   * Sets the animation duration of one ticker from its speed.
   *
   * @param {HTMLElement} wrap
   *   The .ticker-wrap element carrying data-ticker-speed.
   */
  function setDuration(wrap) {
    var speed = parseFloat(wrap.getAttribute('data-ticker-speed'));
    var ticker = wrap.querySelector('.ticker');
    if (!ticker || !(speed > 0)) {
      return;
    }
    var distance = ticker.getBoundingClientRect().width;
    if (distance > 0) {
      ticker.style.animationDuration = (distance / speed).toFixed(2) + 's';
    }
  }

  /**
   * Sets the duration of every ticker that has a speed.
   */
  function setAll() {
    $('.ticker-wrap[data-ticker-speed]').each(function () {
      setDuration(this);
    });
  }

  Backdrop.behaviors.tickerTapeSpeed = {
    attach: function (context) {
      $(context).find('.ticker-wrap[data-ticker-speed]').addBack('.ticker-wrap[data-ticker-speed]').each(function () {
        setDuration(this);
      });
      if (this.listening) {
        return;
      }
      this.listening = true;
      var timer;
      $(window).on('resize.tickerTape', function () {
        clearTimeout(timer);
        timer = setTimeout(setAll, 200);
      });
      if (document.fonts && document.fonts.ready) {
        document.fonts.ready.then(setAll);
      }
    }
  };

})(jQuery);
