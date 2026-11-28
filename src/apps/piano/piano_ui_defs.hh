
#pragma once

#include "ui/ui4/ui_defs.hh"


struct UINode;
struct UIEvent;
struct UIEventReturn;
struct UI;
namespace HID {struct Input; };
struct PianoApp;

#define PIANO_UI_EVENT_CALLBACK_CAST (UIEventReturn (*)(UINode*, UIEvent, void*))    // enable the UI to dispatch any data using void*
#define PIANO_UI_EVENT_CALLBACK_PARAMETERS UINode* node, UIEvent ui_event, PianoApp* piano_app // useful for API changes!

#define PIANO_UI_CALLBACK_CAST (void (*)(UINode*, HID::Input, void*))    // enable the UI to dispatch any data using void*
#define PIANO_UI_CALLBACK_PARAMETERS UINode* node, HID::Input user_input,  PianoApp* piano_app // useful for API changes!


