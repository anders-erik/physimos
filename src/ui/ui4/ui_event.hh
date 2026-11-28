
#pragma once

#include "io/hid/input.hh"

struct UIEventReturn
{
    enum Type
    {
        node_mouse_grab,
        node_mouse_release,
        node_keyboard_grab,
        none,
    } type = Type::none;
};



struct UIEvent
{
    enum Type
    {
        // HID
        mouse_move,
        mouse_press,
        mouse_release,
        mouse_scroll,
        key_press,
        key_release,
        // Non HID
        mouse_enter,
        mouse_exit,
    } type;
    HID::Input user_input;
    bool target_is_grabbed = false;


    UIEvent() = default;
    UIEvent(HID::Input _user_input)
    {
        set_hid(_user_input);
    }
    UIEvent(UIEvent::Type _type)
    {
        type = _type;
    }


    void set_hid(HID::Input _user_input)
    {
        user_input = _user_input;

        if(_user_input.type == HID::UserInputType::MouseMove)
        {
            type = mouse_move;
        }
        else if(_user_input.type == HID::UserInputType::MouseClick && _user_input.data.mouse_click.action == HID::MouseButtonAction::Press)
        {
            type = mouse_press;
        }
        else if(_user_input.type == HID::UserInputType::MouseClick && _user_input.data.mouse_click.action == HID::MouseButtonAction::Release)
        {
            type = mouse_release;
        }
        else if(_user_input.type == HID::UserInputType::ScrollInput)
        {
            type = mouse_scroll;
        }
        else if(_user_input.type == HID::UserInputType::KeyInput && _user_input.data.key_input.action == HID::KeyButtonAction::Press)
        {
            type = key_press;
        }
        else if(_user_input.type == HID::UserInputType::KeyInput && _user_input.data.key_input.action == HID::KeyButtonAction::Release)
        {
            type = key_release;
        }
    }
};

