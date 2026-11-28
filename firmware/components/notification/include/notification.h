#pragma once

/*
 * Sleep notice for the e-paper boards.
 *
 * An e-paper panel keeps whatever was drawn on it after the power is
 * cut, so the device can leave a message on the glass while it is off
 * instead of a blank frame. The editor draws that message as the last
 * thing before deep sleep (editor_ui_show_sleep_notice(), called from
 * main.cpp's pre-sleep hook).
 *
 * The text itself lives in notification_text.c -- edit that file, not
 * this header.
 */

#ifdef __cplusplus
extern "C" {
#endif

#include <stddef.h>

/*
 * Text to show on the e-paper panel when the device goes to sleep.
 * May contain '\n'; the editor picks the largest font of the firmware
 * that fits the whole text on the panel.
 *
 * Returns "" (an empty string) when no notice is wanted: the panel is
 * then wiped blank before power-down, as it was before this feature.
 */
const char *notification_sleep_text(void);

/*
 * Escape every character that is not printable ASCII in `text` as the
 * UTF-8 hex escapes of its bytes ("\\xD0\\x9F" for U+041F) -- the form
 * the C source of notification_text.c stores. Quotes and backslashes
 * are escaped too, '\n' and '\t' become "\\n" and "\\t", and a '\r' is
 * dropped, so the result can be pasted between the quotes of a C
 * literal.
 *
 * Writes at most `out_size` - 1 characters plus a terminating NUL and
 * returns the number of characters written. Safe with NULL text and
 * with out_size 0 (nothing is written then).
 *
 * The firmware runs this on the notice before drawing it and logs the
 * result (editor_ui_show_sleep_notice()), so a notice typed in
 * Cyrillic comes back from the serial log as a ready-to-paste ASCII
 * literal; no tool on the computer is involved.
 */
size_t notification_escape_utf8(const char *text, char *out, size_t out_size);

#ifdef __cplusplus
}
#endif
