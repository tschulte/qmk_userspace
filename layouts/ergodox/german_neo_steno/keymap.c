#include QMK_KEYBOARD_H
#include "debug.h"
#include "action_layer.h"
#include "keymap_german.h"
#include "keymap_steno.h"
#include "keymap_neo2.h"
#include "sendstring_german.h"

enum layers {
    QWERTZ_NEO2, // Neo2 when PC is set to QWERTZ
    NEO2_NEO2,   // Neo2 when PC is set to Neo2
    SYMBOLS,     // SYMBOLS and function keys
    NUMBERS,     // Numbers
    FUNCTIONS,   // keyboard functions
    FKEYS,       // F1-F12
    STENO,       // TxBolt or Gemini Steno Virtual Serial
};

// Macro IDs
enum custom_keycodes {
  CIRC = SAFE_RANGE,
  GRV,
  LESS,
  MORE,
};

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
  /*
    * Keymap: Neo2 when PC is set to QWERTZ
    * (ê, é and è stand for the dead accent key)
    *
    * ,--------------------------------------------------.           ,--------------------------------------------------.
    * |        |   1  |   2  |   3  |   4  |   5  |   ê  |           |   é   |   6  |   7  |   8  |   9  |   0  |   è   |
    * |--------+------+------+------+------+-------------|           |------+------+------+------+------+------+--------|
    * |        |   x  |   v  |   l  |   c  |   w  | PgUp |           | Enter|   k  |   h  |   g  |   f  |   q  |   ß    |
    * |--------+------+------+------+------+------|      |           |      |------+------+------+------+------+--------|
    * | Tab    |   u  |   i  |   a  |   e  |   o  |------|           |------|   s  |   n  |   r  |   t  |   d  |   y    |
    * |--------+------+------+------+------+------| PgDn |           |  Del |------+------+------+------+------+--------|
    * |        |   ü  |   ö  |   ä  |   p  |   z  |      |           |      |   b  |   m  |   ,  |   .  |   j  | Backsp |
    * `--------+------+------+------+------+-------------'           `-------------+------+------+------+------+--------'
    *   | App  | LGui |      |      |  L3  |                                       |   L4 |      |  ESC | RGui |      |
    *   `----------------------------------'                                       `----------------------------------'
    *                                        ,-------------.       ,-------------.
    *                                        |  L6  |  L5  |       |      |  L1  |
    *                                 ,------|------|------|       |------+------+------.
    *                                 |      |      | LAlt |       | RAlt |      |      |
    *                                 |  L2  |LShift|------|       |------|RShift| Space|
    *                                 |      |      | LCtrl|       | RCtrl|      |      |
    *                                 `--------------------'       `--------------------'
    */
    [QWERTZ_NEO2] = LAYOUT_ergodox_pretty(
      KC_NO,     KC_1,    KC_2,    KC_3,     KC_4,        KC_5,  DE_CIRC,             DE_ACUT,     KC_6,   KC_7,   KC_8,    KC_9,   KC_0,    DE_GRV,
      KC_NO,     DE_X,    DE_V,    DE_L,     DE_C,        DE_W,  KC_PGUP,             KC_ENT,      DE_K,   DE_H,   DE_G,    DE_F,   DE_Q,    DE_SS,
      KC_TAB,    DE_U,    DE_I,    DE_A,     DE_E,        DE_O,                                    DE_S,   DE_N,   DE_R,    DE_T,   DE_D,    DE_Y,
      KC_NO,     DE_UDIA, DE_ODIA, DE_ADIA,  DE_P,        DE_Z,  KC_PGDN,             KC_DEL,      DE_B,   DE_M,   KC_COMM, KC_DOT, DE_J,    KC_BSPC,
      KC_APP,    KC_LGUI, KC_NO,   KC_NO,    MO(NUMBERS),                                           MO(FUNCTIONS), KC_NO,   KC_ESC, KC_RGUI, KC_NO,
                                                        TG(STENO),  MO(FKEYS),       KC_NO,   PDF(NEO2_NEO2),
                                                                     KC_LALT,         KC_RALT,
                                           MO(SYMBOLS), KC_LSFT,     KC_LCTL,         KC_RCTL,     KC_RSFT, KC_SPC
  ),
  /*
    * Keymap: Layer 1: Neo2 when PC is set to Neo2
    *
    * ,--------------------------------------------------.           ,--------------------------------------------------.
    * |        |   1  |   2  |   3  |   4  |   5  |   ê  |           |   é   |   6  |   7  |   8  |   9  |   0  |   è   |
    * |--------+------+------+------+------+-------------|           |------+------+------+------+------+------+--------|
    * |        |   x  |   v  |   l  |   c  |   w  |      |           |      |   k  |   h  |   g  |   f  |   q  |   ß    |
    * |--------+------+------+------+------+------|      |           |      |------+------+------+------+------+--------|
    * | Tab    |   u  |   i  |   a  |   e  |   o  |------|           |------|   s  |   n  |   r  |   t  |   d  |   y    |
    * |--------+------+------+------+------+------|      |           |      |------+------+------+------+------+--------|
    * |        |   ü  |   ö  |   ä  |   p  |   z  |      |           |      |   b  |   m  |   ,  |   .  |   j  |        |
    * `--------+------+------+------+------+-------------'           `-------------+------+------+------+------+--------'
    *   |      |      |      |      |      |                                       |      |      |      |      |      |
    *   `----------------------------------'                                       `----------------------------------'
    *                                        ,-------------.       ,-------------.
    *                                        |      |      |       |      |      |
    *                                 ,------|------|------|       |------+------+------.
    *                                 |      |      |      |       |      |      |      |
    *                                 | CAPS |      |------|       |------|      |      |
    *                                 |      |      |      |       |      |      |      |
    *                                 `--------------------'       `--------------------'
    */
  [NEO2_NEO2] = LAYOUT_ergodox_pretty(
      KC_NO,   NE_1,    NE_2,    NE_3,    NE_4,   NE_5, NE_CIRC,               NE_ACUT,   NE_6,   NE_7,   NE_8,    NE_9,   NE_0,    NE_GRV,
      KC_NO,   NE_X,    NE_V,    NE_L,    NE_C,   NE_W, KC_PGUP,               KC_ENT,    NE_K,   NE_H,   NE_G,    NE_F,   NE_Q,    NE_SS,
      KC_TAB,  NE_U,    NE_I,    NE_A,    NE_E,   NE_O,                                   NE_S,   NE_N,   NE_R,    NE_T,   NE_D,    NE_Y,
      KC_NO,   NE_UDIA, NE_ODIA, NE_ADIA, NE_P,   NE_Z, KC_PGDN,               KC_DEL,    NE_B,   NE_M,   NE_COMM, NE_DOT, NE_J,    KC_BSPC,
      KC_APP,  KC_LGUI, KC_NO,   KC_NO,   MO(NUMBERS),                                     MO(FUNCTIONS), KC_NO,   KC_ESC, KC_RGUI, KC_NO,
                                                 TG(STENO),  MO(FKEYS),       KC_NO,  PDF(QWERTZ_NEO2),
                                                              KC_LALT,         KC_RALT,
                                          NE_L3L, KC_LSFT,    KC_LCTL,         KC_RCTL, KC_RSFT, KC_SPC
  ),
  /*
    * Keymap: Layer 2: Symbols and function keys
    *
    * ,--------------------------------------------------.           ,--------------------------------------------------.
    * |        |      |      |      |      |      |      |           |      |      |      |      |      |      |        |
    * |--------+------+------+------+------+-------------|           |------+------+------+------+------+------+--------|
    * |        |      |   _  |   [  |   ]  |   ^  |      |           |      |   !  |   <  |   >  |   =  |   &  |        |
    * |--------+------+------+------+------+------|      |           |      |------+------+------+------+------+--------|
    * |        |   \  |   /  |   {  |   }  |   *  |------|           |------|   ?  |   (  |   )  |   -  |   :  |   @    |
    * |--------+------+------+------+------+------|      |           |      |------+------+------+------+------+--------|
    * |        |   #  |   $  |   |  |   ~  |   `  |      |           |      |   +  |   %  |   "  |   '  |   ;  |        |
    * `--------+------+------+------+------+-------------'           `-------------+------+------+------+------+--------'
    *   |      |      |      |      |      |                                       |      |      |      |      |      |
    *   `----------------------------------'                                       `----------------------------------'
    *                                        ,-------------.       ,-------------.
    *                                        |      |      |       |      |      |
    *                                 ,------|------|------|       |------+------+------.
    *                                 |      |      |      |       |      |      |      |
    *                                 |      |      |------|       |------|      |      |
    *                                 |      |      |      |       |      |      |      |
    *                                 `--------------------'       `--------------------'
    */
  [SYMBOLS] = LAYOUT_ergodox_pretty(
      KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,      KC_TRNS,  KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
      KC_TRNS, KC_TRNS, DE_UNDS, DE_LBRC, DE_RBRC, CIRC, KC_TRNS,         KC_TRNS,  DE_EXLM, LESS, MORE, DE_EQL,  DE_AMPR, KC_TRNS,
      KC_TRNS, DE_BSLS, DE_SLSH, DE_LCBR, DE_RCBR, DE_ASTR,                         DE_QUES,  DE_LPRN, DE_RPRN, DE_MINS, DE_COLN, DE_AT,
      KC_TRNS, DE_HASH, DE_DLR,  DE_PIPE, DE_TILD, GRV,  KC_TRNS,         KC_TRNS,  DE_PLUS, DE_PERC, DE_DQUO, DE_QUOT, DE_SCLN, KC_TRNS,
      KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,                                           KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
                                                      KC_TRNS, KC_TRNS,      KC_TRNS, KC_TRNS,
                                                               KC_TRNS,      KC_TRNS,
                                            KC_TRNS,  KC_TRNS, KC_TRNS,      KC_TRNS, KC_TRNS, KC_TRNS
  ),
  /*
    * Keymap: Layer 3: Numbers
    *
    * ,--------------------------------------------------.           ,--------------------------------------------------.
    * |        |      |      |      |      |      |      |           |      |      |      |      |      |      |        |
    * |--------+------+------+------+------+-------------|           |------+------+------+------+------+------+--------|
    * |        |      |      |      |      |      |      |           |      |      |  7   |  8   |  9   |   +  |    -   |
    * |--------+------+------+------+------+------|      |           |      |------+------+------+------+------+--------|
    * |        |      |      |      |      |      |------|           |------|      |  4   |  5   |  6   |   ,  |    .   |
    * |--------+------+------+------+------+------|      |           |      |------+------+------+------+------+--------|
    * |        |      |      |      |      |      |      |           |      |      |  1   |  2   |  3   |   ;  |        |
    * `--------+------+------+------+------+-------------'           `-------------+------+------+------+------+--------'
    *   |      |      |      |      |      |                                       |  0   |      |      |      |      |
    *   `----------------------------------'                                       `----------------------------------'
    *                                        ,-------------.       ,-------------.
    *                                        |      |      |       |      |      |
    *                                 ,------|------|------|       |------+------+------.
    *                                 |      |      |      |       |      |      |      |
    *                                 |      |      |------|       |------|      |      |
    *                                 |      |      |      |       |      |      |      |
    *                                 `--------------------'       `--------------------'
    */
  [NUMBERS] = LAYOUT_ergodox_pretty(
      KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,      KC_TRNS,  KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
      KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,      KC_TRNS,  KC_TRNS, KC_7,    KC_8,    KC_9,    DE_PLUS, DE_MINS,
      KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,                         KC_TRNS, KC_4,    KC_5,    KC_6,    DE_COMM, DE_DOT,
      KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,      KC_TRNS,  KC_TRNS, KC_1,    KC_2,    KC_3,    DE_SCLN, KC_TRNS,
      KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,                         KC_0,    KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
                                                    KC_TRNS, KC_TRNS,      KC_TRNS, KC_TRNS,
                                                             KC_TRNS,      KC_TRNS,
                                          KC_TRNS,  KC_TRNS, KC_TRNS,      KC_TRNS, KC_TRNS, KC_TRNS
  ),
  /*
    * Keymap: Layer 4: Keyboard functions
    *
    * ,--------------------------------------------------.           ,--------------------------------------------------.
    * |        |      |      |      |      |      |      |           |      |      |      |      |      |      |        |
    * |--------+------+------+------+------+-------------|           |------+------+------+------+------+------+--------|
    * |        | PgUp | Backs|  Up  |  Del | PgDn |      |           |      |      |      |      |      |      |        |
    * |--------+------+------+------+------+------|      |           |      |------+------+------+------+------+--------|
    * |        | Home | Left | Down | Right|  End |------|           |------|      |      |      |      |      |        |
    * |--------+------+------+------+------+------|      |           |      |------+------+------+------+------+--------|
    * |        |      |  Tab |      | Enter|      |      |           |      |      |      |      |      |      |        |
    * `--------+------+------+------+------+-------------'           `-------------+------+------+------+------+--------'
    *   |      |      |      |      |      |                                       |      |      |      |      |      |
    *   `----------------------------------'                                       `----------------------------------'
    *                                        ,-------------.       ,-------------.
    *                                        |      |      |       |      |      |
    *                                 ,------|------|------|       |------+------+------.
    *                                 |      |      |      |       |      |      |      |
    *                                 |      |      |------|       |------|      |      |
    *                                 |      |      |      |       |      |      |      |
    *                                 `--------------------'       `--------------------'
    */
  [FUNCTIONS] = LAYOUT_ergodox_pretty(
      KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,      KC_TRNS,  KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
      KC_TRNS, KC_PGUP, KC_BSPC, KC_UP,   KC_DEL, KC_PGDN, KC_TRNS,       KC_TRNS,  KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
      KC_TRNS, KC_HOME, KC_LEFT, KC_DOWN, KC_RGHT, KC_END,                          KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
      KC_TRNS, KC_TRNS, KC_TAB,  KC_TRNS, KC_ENT,  KC_TRNS, KC_TRNS,      KC_TRNS,  KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
      KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,                                           KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
                                                     KC_TRNS, KC_TRNS,      KC_TRNS, KC_TRNS,
                                                              KC_TRNS,      KC_TRNS,
                                            KC_TRNS, KC_TRNS, KC_TRNS,      KC_TRNS, KC_TRNS, KC_TRNS
  ),
  /*
    * Keymap: Layer 5: F1-F12
    *
    * ,--------------------------------------------------.           ,--------------------------------------------------.
    * | Boot   |      |      |      |      |      |      |           |      |  F10  |  F11  | F12  |    |      |        |
    * |--------+------+------+------+------+-------------|           |------+------+------+------+------+------+--------|
    * |        |      |      |      |      |      |      |           |      |  F7  |  F8  |  F9  |      |      |        |
    * |--------+------+------+------+------+------|      |           |      |------+------+------+------+------+--------|
    * |        |      |      |      |      |      |------|           |------|  F4  |  F5  |  F6  |      |      |        |
    * |--------+------+------+------+------+------|      |           |      |------+------+------+------+------+--------|
    * |        |      |      |      |      |      |      |           |      |  F1  |   F2 |  F3  |      |      |        |
    * `--------+------+------+------+------+-------------'           `-------------+------+------+------+------+--------'
    *   |      |      |      |      |      |                                       |      |      |      |      |      |
    *   `----------------------------------'                                       `----------------------------------'
    *                                        ,-------------.       ,-------------.
    *                                        |      |  L0  |       |      |      |
    *                                 ,------|------|------|       |------+------+------.
    *                                 |      |      |      |       |      |      |      |
    *                                 |      |      |------|       |------|      |      |
    *                                 |      |      |      |       |      |      |      |
    *                                 `--------------------'       `--------------------'
    */
  [FKEYS] = LAYOUT_ergodox_pretty(
      QK_BOOT,   KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,      KC_TRNS,  KC_TRNS,  KC_F10,  KC_F11,  KC_F12,   KC_TRNS, KC_TRNS,
      KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,        KC_TRNS,  KC_TRNS,   KC_F7,   KC_F8,   KC_F9,   KC_TRNS, KC_TRNS,
      KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,                           KC_TRNS,   KC_F4,   KC_F5,   KC_F6,   KC_TRNS, KC_TRNS,
      KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,        KC_TRNS,  KC_TRNS,   KC_F1,   KC_F2,   KC_F3,   KC_TRNS, KC_TRNS,
      KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,                                               KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
                                                     KC_TRNS, KC_TRNS,      KC_TRNS, KC_TRNS,
                                                              KC_TRNS,      KC_TRNS,
                                            KC_TRNS, KC_TRNS, KC_TRNS,      KC_TRNS, KC_TRNS, KC_TRNS
  ),

  /* Keymap Layer 6: TxBolt or Gemini (Serial)
    *
    * ,--------------------------------------------------.           ,--------------------------------------------------.
    * |        |      |      |      |      |      |      |           |      |      |      |      |      |      |        |
    * |--------+------+------+------+------+-------------|           |------+------+------+------+------+------+--------|
    * |        |   #  |   #  |   #  |   #  |   #  |      |           |      |   #  |   #  |   #  |   #  |   #  |   #    |
    * |--------+------+------+------+------+------|      |           |      |------+------+------+------+------+--------|
    * |        |   S  |   T  |   P  |   H  |   *  |------|           |------|   *  |   F  |   P  |   L  |   T  |   D    |
    * |--------+------+------+------+------+------|      |           |      |------+------+------+------+------+--------|
    * |        |   S  |   K  |   W  |   R  |   *  |      |           |      |   *  |   R  |   B  |   G  |   S  |   Z    |
    * `--------+------+------+------+------+-------------'           `-------------+------+------+------+------+--------'
    *   |      |      |      |      |      |                                       |      |      |      |      |      |
    *   `----------------------------------'                                       `----------------------------------'
    *                                        ,-------------.       ,-------------.
    *                                        |      |      |       |      |      |
    *                                 ,------|------|------|       |------+------+------.
    *                                 |      |      |      |       |      |      |      |
    *                                 |   A  |   O  |------|       |------|   E  |   U  |
    *                                 |      |      |      |       |      |      |      |
    *                                 `--------------------'       `--------------------'
    */
  // TxBolt or Gemini over Serial
  [STENO] = LAYOUT_ergodox_pretty(
      KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,      KC_NO,    KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,
      KC_NO,   STN_N1,  STN_N2,  STN_N3,  STN_N4,  STN_N5,  KC_NO,      KC_NO,    STN_N6,  STN_N7,  STN_N8,  STN_N9,  STN_NA,  STN_NB,
      KC_NO,   STN_S1,  STN_TL,  STN_PL,  STN_HL,  STN_ST1,                       STN_ST3, STN_FR,  STN_PR,  STN_LR,  STN_TR,  STN_DR,
      KC_NO,   STN_S2,  STN_KL,  STN_WL,  STN_RL,  STN_ST2, KC_NO,      KC_NO,    STN_ST4, STN_RR,  STN_BR,  STN_GR,  STN_SR,  STN_ZR,
      KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,                                           KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,
                                                     KC_TRNS, KC_NO,      KC_NO,   KC_NO,
                                                              KC_NO,      KC_NO,
                                            STN_A,   STN_O,   KC_NO,      KC_NO,   STN_E,   STN_U
  )
};

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
  if (record->event.pressed) {
    switch (keycode) {
      case CIRC:
        SEND_STRING("^");
        break;
      case GRV:
        SEND_STRING("`");
        break;
      case LESS:
        SEND_STRING("<");
        break;
      case MORE:
        SEND_STRING(">");
        break;
    }
  }
  return true;
};

uint16_t scan_no = 0;

// Runs just one time when the keyboard initializes.
void matrix_init_user(void) {

  steno_set_mode(STENO_MODE_BOLT);
  // or
  // steno_set_mode(STENO_MODE_GEMINI);
};

// Runs constantly in the background, in a loop.
void matrix_scan_user(void) {
  uint8_t default_layer = biton32(default_layer_state);
  uint8_t layer = biton32(layer_state);
  ergodox_led_all_off();
  if (default_layer == QWERTZ_NEO2) {
    ergodox_right_led_1_on();
  } else if (default_layer == NEO2_NEO2) {
    ergodox_right_led_2_on();
  }
  if (layer == STENO) {
    ergodox_right_led_3_on();
  }
  if (default_layer == NEO2_NEO2) {
    scan_no++;
    if ((scan_no % 1000) < 500) {
        // blink ergodox_led
        ergodox_board_led_on();
    }
  } else {
    scan_no = 0;
  }
  switch (layer) {
    case STENO:
      ergodox_board_led_on();
      break;
    default:
      // none
      break;
    }
};
