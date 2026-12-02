
#pragma once

#include "lib/str.hh"

#define maxsize2(a, b) (sizeof(a) > sizeof(b) ? sizeof(a) : sizeof(b))
#define maxsize3(a, b, c) (maxsize2(a, b) > sizeof(c) ? maxsize2(a, b) : sizeof(c))

struct UINodeDataBase { int i;};
struct UINodeDataLabel { Str str; };
struct UINodeDataButton { Str str; };

#define UI_NODE_COMPONENT_MAX_SIZE maxsize3(UINodeDataBase, UINodeDataLabel, UINodeDataButton)

struct UINodeDataManager 
{
    enum class Type
    {
        Base,
        Label,
        Button,
    } node_type = Type::Base;
    char data[UI_NODE_COMPONENT_MAX_SIZE] = {0x0};



    void set(Type _type)
    {
        node_type = _type;
        void* data_ptr = (void*)data;

        switch (node_type)
        {
        case Type::Base:
            // UINodeDataBase* base_ptr = (UINodeDataBase*) data_ptr;
            // *base_ptr = UINodeDataBase();
            (*(UINodeDataBase*)data_ptr) = UINodeDataBase();
            // data_ptr = (UINodeDataBase*)(UINodeDataBase());
            // new(data_ptr) UINodeDataBase();
            break;
        case Type::Label:
            (*(UINodeDataLabel*)data_ptr) = UINodeDataLabel();
            break;

        default:
            break;
        }
    }


    void unset()
    {
        void* data_ptr = (void*)data;

        switch (node_type)
        {
        case Type::Base:
            (*(UINodeDataBase*)data_ptr).~UINodeDataBase();
            break;
        case Type::Label:
            (*(UINodeDataLabel*)data_ptr).~UINodeDataLabel();
            break;

        default:
            break;
        }

        node_type = Type::Base;
    }
    
};
