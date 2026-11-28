<?php
/**
 * @file
 * Default view template to display content using ticker_tape layout_type.
 *
 * Variables: $rows, $row_classes, and $wrap_attributes for the wrapper (class
 * ticker-wrap, plus data-ticker-speed when a speed is set).
 */
 ?>

<div<?php print backdrop_attributes($wrap_attributes); ?>>
  <div class="ticker">
    <?php foreach ($rows as $id => $row) : ?>
      <div class="<?php print 'ticker__item ' . implode(' ', $row_classes[$id]); ?>">
        <?php print $row; ?>
      </div>
    <?php endforeach; ?>
  </div>
</div>
