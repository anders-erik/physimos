
#pragma once

#include "lib/str.hh"

#include "ui_event.hh"
#include "ui_defs.hh"


UIEventReturn ui_node_data_label_callback(UI_CALLBACK_PARAMS(void));

#define maxsize2(a, b) (sizeof(a) > sizeof(b) ? sizeof(a) : sizeof(b))
#define maxsize3(a, b, c) (maxsize2(a, b) > sizeof(c) ? maxsize2(a, b) : sizeof(c))

struct UINodeDataNone {};
struct UINodeDataLabel { Str str; };
struct UINodeDataButton { Str str; };

#define UI_NODE_COMPONENT_MAX_SIZE maxsize3(UINodeDataNone, UINodeDataLabel, UINodeDataButton)

struct UINodeDataManager 
{
    enum class Type
    {
        None,
        Label,
        Button,
    } node_type = Type::None;
    char data[UI_NODE_COMPONENT_MAX_SIZE] = {0x0};

    UINodeDataNone& get_none() { return (*(UINodeDataNone*)data);}
    UINodeDataLabel& get_label() { return (*(UINodeDataLabel*)data);}
};
