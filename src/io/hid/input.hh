
#pragma once


#include "math/vecmat.hh"


#include "mouse_input.hh"
#include "key_input.hh"
#include "scroll_input.hh"
#include "key_modifiers.hh"

namespace HID
{

enum class UserInputType
{
    MouseMove,
    MouseClick,
    KeyInput,
    ScrollInput,
    None,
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


struct Input
{
    // What happened
    UserInputType type = UserInputType::None;
    UserInputData data;

    // What was the state when the event happened
    // KeyModifierState key_modifiers;
    HID::ModKeys key_modifiers;
    MouseButtonState mouse_button_state;
    

    Input() {}
    Input(UserInputType _event_type, UserInputData _event_data) 
        :   type {_event_type},
            data {_event_data}
    {}
    Input(UserInputType _event_type, UserInputData _event_data, HID::ModKeys _key_modifiers) 
        :   type {_event_type},
            data {_event_data},
            key_modifiers {_key_modifiers}
    {}

    bool is_mouse_click() { return (type == UserInputType::MouseClick) ? true : false; }
    bool is_mouse_press() { return is_mouse_click() && data.mouse_click.action == MouseButtonAction::Press; }
    bool is_mouse_release() { return is_mouse_click() && data.mouse_click.action == MouseButtonAction::Release; }

    bool is_mouse_move() { return (type == UserInputType::MouseMove) ? true : false; }

    bool is_key_input() { return (type == UserInputType::KeyInput) ? true : false; }

    bool is_scroll_input() { return (type == UserInputType::ScrollInput) ? true : false; }
    bool is_scroll_up() { return is_scroll_input() && (data.scroll_input.scroll_direction == ScrollDirection::Up) ? true : false; }
    bool is_scroll_down() { return is_scroll_input() && (data.scroll_input.scroll_direction == ScrollDirection::Down) ? true : false; }
};
};