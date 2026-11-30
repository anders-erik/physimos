#pragma once


#include "ui_node.hh"




struct UINodeLabel : public UINode
{
    Str content = "Label";

    void hello_from_label() { Print::ln("Hello from label!"); }
};