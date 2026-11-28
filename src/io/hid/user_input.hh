
#pragma once


#include "math/vecmat.hh"


#include "mouse_input.hh"
#include "key_input.hh"
#include "scroll_input.hh"
#include "key_modifiers.hh"


enum class UserInputType
{
    MouseMove,
    MouseClick,
    KeyInput,
    ScrollInput
};



union UserInputData
{
    MouseMovement move;
    MouseClick mouse_click;
    KeyInput key_input;
    ScrollInput scroll_input;

    UserInputData() {}
    UserInputData(MouseMovement _move) : move{_move} {}
    UserInputData(MouseClick _mouse_click) : mouse_click{_mouse_click} {}
    UserInputData(KeyInput _key_input) : key_input {_key_input} {}
    UserInputData(ScrollInput _scroll_input) : scroll_input {_scroll_input} {}
};



struct MouseButtonState
{
    bool primary_down = false;
    bool secondary_down = false;
    bool tertiary_down = false;
};


struct UserInput
{
    // What happened
    UserInputType event_type;
    UserInputData event_data;

    // What was the state when the event happened
    // KeyModifierState key_modifiers;
    HID::ModKeys key_modifiers;
    MouseButtonState mouse_button_state;
    

    UserInput() {}
    UserInput(UserInputType _event_type, UserInputData _event_data) 
        :   event_type {_event_type},
            event_data {_event_data}
    {}
    UserInput(UserInputType _event_type, UserInputData _event_data, HID::ModKeys _key_modifiers) 
        :   event_type {_event_type},
            event_data {_event_data},
            key_modifiers {_key_modifiers}
    {}

    bool is_mouse_move() { return (event_type == UserInputType::MouseMove) ? true : false; }
    bool is_mouse_click() { return (event_type == UserInputType::MouseClick) ? true : false; }
    bool is_key_input() { return (event_type == UserInputType::KeyInput) ? true : false; }
    bool is_scroll_input() { return (event_type == UserInputType::ScrollInput) ? true : false; }
};
