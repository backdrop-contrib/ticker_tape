# Ticker Tape
A Views plugin to create a smooth horizontal news-like ticker tape, also called a scrolling marquee, using only CSS on an infinite loop.

## Requirements:
Views (in core)

## Installation:
Install this module using the official Backdrop CMS instructions at https://docs.backdropcms.org/documentation/extend-with-modules

## Documentation:
Create a new View with a Block.

Select the "Horizontal Ticker Tape" Format

Configure the Settings for the Horizontal Ticker Tape
 - CSS Padding between items.
 - CSS Padding between fields.
 - CSS Height of the wrapper.
 - Duration in seconds.
 - Speed in pixels per second (optional). When set, this overrides the duration: the ticker scrolls at a steady speed however long it is, and the duration is worked out in the browser from its width. 0 uses the duration in seconds.
 - Select Flex direction.

Changes to these settings show on the next page load.

Add fields

Under "Block Settings"
Add a block name under "Block admin label"

Save View

Configure page layout and add the Views Block.


## TODO - Add documentation
Additional documentation is located in the Wiki: https://github.com/backdrop-contrib/ticker_tape/wiki

## Issues:
Bugs and Feature requests should be reported in the Issue Queue: https://github.com/backdrop-contrib/ticker_tape/issues

## View live sites to see the module in action.
 - https://backdrop-cms.guide/tutorials/ticker-tape-css

## Security
Reviewed on 28 November 2026 for the kinds of vulnerability reported in the Drupal security advisories of 7 October to 25 November 2026. Those advisories were for Drupal 10/11 and do not apply to Backdrop directly; this module was checked for the same classes of mistake.

Please report security issues privately to security@backdropcms.org, not in the issue queue.

## Current Maintainer(s):
- [Steve Moorhouse (albanycomputers)] (https://github.com/albanycomputers)
- Seeking additional maintainers or contributors

## Credits / Inspiration:
 - Inspired by the code on CodePen - https://codepen.io/lewismcarey/pen/GJZVoG
 - Lewis Carey on Codepen.io - https://codepen.io/lewismcarey
 - @argiepiano - Refactoring my code.
 - From November 2026, bug fixes and enhancements have been made with AI assistance.

## Sponsorship:
 - [Albany Computer Services] (https://www.albany-computers.co.uk)
 - [Albany Web Design] (https://www.albanywebdesign.co.uk)
 - [Albany Hosting] (https://www.albany-hosting.co.uk)

## License
This project is GPL v3 software. See the LICENSE.txt file in this directory for complete text.
