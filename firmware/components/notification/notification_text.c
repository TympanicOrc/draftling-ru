/*
 * THE SLEEP NOTICE TEXT -- edit this file to change what the e-paper
 * screen shows while the device is off.
 *
 * Why it stays on the screen: e-paper keeps its last image without
 * power, so the notice is what the user sees until the next wake-up.
 * The editor picks the largest font of the firmware that fits the
 * whole text on the panel (the shorter the text, the bigger the
 * letters), then does one clean full refresh before the panel is put
 * to sleep.
 *
 * ASCII-ONLY EXCEPTION: this file is the one place in the repository
 * where non-ASCII characters may appear, and only inside the SLEEP_TEXT
 * constant marked below (see "Code Style" in AGENTS.md). Type the
 * notice in the language you want -- Cyrillic, accented Latin,
 * anything -- and save the file as UTF-8. Everything else here
 * (comments, code) stays ASCII.
 *
 * The Cyrillic glyphs come from the Cyrillic font subset, which is
 * compiled in with the Ukrainian or the Russian keyboard layout
 * (CONFIG_DRAFTLING_HAS_CYRILLIC); a build with neither layout would
 * show empty boxes instead of those letters.
 *
 * The firmware prints the escaped form of the notice on the serial log
 * (ESP_LOGI, "Sleep notice: ..."), produced on the device by
 * notification_escape_utf8(), e.g.
 *
 *     "Draftling\n"
 *     "\xD0\xA1\xD0\xBF\xD0\xBE\xD0\xBA\xD0\xBE\xD0\xB9\xD0\xBD\xD0\xBE\xD0\xB9"
 *     " \xD0\xBD\xD0\xBE\xD1\x87\xD0\xB8"
 *
 * ("Draftling" and the Russian for "Good night"). No converter on the
 * computer is needed.
 *
 * Return "" (an empty string) from notification_sleep_text() below to
 * turn the notice off: the panel is then wiped blank before the device
 * powers down, as it was before this feature existed.
 */

#include "notification.h"

#include <stdio.h>
#include <string.h>

/* ==================================================================
 *                  EDIT THE SLEEP NOTICE TEXT HERE
 * ==================================================================
 * This block is the one place in the repository where non-ASCII text
 * is allowed (see AGENTS.md, "Code Style"): type the notice in any
 * language and save the file as UTF-8. '\n' starts a new line; long
 * lines are word-wrapped on the panel. Keep it short -- the shorter the
 * text, the larger the font the editor can use.
 * ================================================================== */
static const char SLEEP_TEXT[] =
    "Устройство дремлет\n"
    "\n"
    "Не забудь сохранить свой файл.\n"
    "\n"
    "Нажми на зеленую кнопку"\n
    "для продолжения работы.";
/* ==================================================================
 *               END OF THE SLEEP NOTICE TEXT BLOCK
 * ================================================================== */

const char *notification_sleep_text(void)
{
    return SLEEP_TEXT;
}

size_t notification_escape_utf8(const char *text, char *out, size_t out_size)
{
    if (!out || out_size == 0) return 0;
    out[0] = '\0';
    if (!text) return 0;

    size_t written = 0;
    for (const unsigned char *p = (const unsigned char *)text; *p; p++) {
        char piece[8];
        const char *esc = piece;
        if (*p == '"') {
            esc = "\\\"";
        } else if (*p == '\\') {
            esc = "\\\\";
        } else if (*p == '\n') {
            esc = "\\n";
        } else if (*p == '\t') {
            esc = "\\t";
        } else if (*p == '\r') {
            continue;               /* a CRLF text file */
        } else if (*p >= 0x20 && *p < 0x7F) {
            piece[0] = (char)*p;
            piece[1] = '\0';
        } else {
            /* Every byte of a UTF-8 sequence, one escape each. */
            snprintf(piece, sizeof(piece), "\\x%02X", (unsigned)*p);
        }
        size_t n = strlen(esc);
        if (written + n > out_size - 1) break;   /* truncate safely */
        memcpy(out + written, esc, n);
        written += n;
    }
    out[written] = '\0';
    return written;
}
