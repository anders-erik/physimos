
#pragma once

#include <cstdlib>

#include "lib/bitmap.hh"
#include "lib/arr.hh"
#include "lib/defs.hh"

#include "ui_box.hh"
#include "ui_event.hh"
#include "ui_font_bitmap.hh"
#include "ui_components.hh"
#include "ui_defs.hh"

struct UINodeVisibility
{
    enum Type
    {
        COLOR,
        BITMAP,
        NONE,
    } type;

    union Value
    {
        PX32 color;
        Bitmap* bitmap;
        void* null;
    } value;

    UINodeVisibility() = default;

    void set_color(PX32 _color)
    {
        try_delete_bitmap();

        type = COLOR;
        value.color = _color;
    }

    void set_none()
    {
        try_delete_bitmap();

        type = NONE;
        value.null = nullptr;
    }

    // void set_bitmap()
    // {
    //     try_delete_bitmap();

    //     type = BITMAP;
    //     value.bitmap = new Bitmap(10, 10);
    //     value.bitmap->set_format(PX32F::ARGB);
    //     value.bitmap->clear(0xFFFFFFFF);
    // }

    void set_bitmap(uint _width, uint _height)
    {
        try_delete_bitmap();

        type = BITMAP;
        value.bitmap = new Bitmap(_width, _height);
        value.bitmap->set_format(PX32F::ARGB);
        value.bitmap->clear(0xFFFFFFFF);
    }

    void try_delete_bitmap()
    {
        if(type == BITMAP)
            delete value.bitmap;
    }


    ~UINodeVisibility()
    {
        try_delete_bitmap();
    }
};




/* Base node class of UI4 framework */
struct UINode
{
    UINode* parent = nullptr; // Parent, and also owner, of the current node
    Arr<UINode*> children; // Pointers to children of the current node. NOTE: all children are directly owned by the current node!
    UIBox box; // Describes the size and position of the UINode. The position is relative to the parent origin!
    UINodeVisibility visibility; // Describes the vasual characteristics of the node. This is mostly used by the renderer.
    UIEventReturn (*event_callback)(UINode*, UIEvent, void*) = nullptr; // Main event callback function
    void* uic = nullptr; // Points to the component that controls the node

    UINodeDataManager data_manager;

    

    // enum class UINodeType
    // {
    //     Base,
    //     Label,
    //     Button,
    // } node_type = UINodeType::Base;

    /* Used for typed nodes that provide data pointers for basic types */
    enum class DataType
    {
        ptr,
        f64_ptr,
        i32_ptr,
        Str_ptr,
        i64,
        None,
    } data_type = DataType::None;
    enum class DataLifetime
    {
        Forever, // the owner of bound data will always outlive the UI
        Frame,   // The lifetime of the is only guaranteed during the current frame
    } data_lifetime = DataLifetime::Frame;
    
    union Data
    {
        void* PTR;
        f64* F64_PTR;
        Str* STR_PTR;
        i64  I64;
        u8 NONE[8] = {0};
    } data_;
    static_assert(sizeof(Data) == 8);

    enum class NodeType
    {
        Base,
        String
    } type = NodeType::Base;
    Str str; // used for rendering a string NOT bound using the data type. e.g. a label




    UINode()
    {
        init();
    }
    UINode(d2 _pos, d2 _size)
        :   box {_pos, _size}
    {
        init();
    }
    UINode(UINodeDataManager::Type _node_type)
    {
        set(_node_type);
    }
    ~UINode()
    {
        for(uint i = 0; i < children.count(); i ++)
        {
            // free(children[i]);
        }
    }


    void init();
    // UINode* child_add();
    // UINode* child_add(UINodeType _node_type);
    // void child_delete(UINode* node_to_delete);
    // void delete_node_descendants();


    UIEventReturn trigger_ui_event(UIEvent ui_event, void* data_ptr)
    {
        if(event_callback == nullptr) return {};
        // return event_callback == nullptr ? false : true; 
        return event_callback(this, ui_event, data_ptr);
    }


    void* get_data_ptr() {if(data_type != DataType::ptr) throw; return data_.PTR;}
    f64*  get_data_f64_ptr() {if(data_type != DataType::f64_ptr) throw; return data_.F64_PTR;}
    Str*  get_data_Str_ptr() {if(data_type != DataType::Str_ptr) throw; return data_.STR_PTR;}
    i64   get_data_i64() {if(data_type != DataType::i64) throw; return data_.I64;}
    
    template <typename T>
    void set_data(DataType _data_type, T _data)
    {
        data_type = _data_type;

        switch (data_type)
        {
        case DataType::ptr:
            data_.PTR = (void*) _data;
            break;
        case DataType::f64_ptr:
            data_.F64_PTR = (f64*) _data;
            break;
        case DataType::Str_ptr:
            data_.STR_PTR = (Str*)_data;
            break;
        case DataType::i64:
            data_.I64 = (i64)_data;
            break;
        
        default:
            break;
        }

        data_lifetime = DataLifetime::Frame;
    }

    // void set_data(DataType _data_type, i64 _integer)
    // {
    //     data_type = _data_type;
    //     data_ = _integer;
    //     data_lifetime = DataLifetime::Frame;
    // }

    bool is_type(DataType _data_type)
    {
        if(_data_type != data_type)
            return false;

        return true;
    }

    // Bitmap* set_bitmap()
    // {
    //     visibility.set_bitmap(box.size.x, box.size.y);
    //     return visibility.value.bitmap;
    // }

    /*  */
    void set_str(Str _str)
    {
        type = NodeType::String;
        // double char_width = 20;
        // double char_height = 30;
        double char_width = 12;
        double char_height = 23;
        // int font_pixel_size = font_size * 1.5;

        double size_factor =  (char_height / 150.0);
        // double char_width = char_height * (80.0 / 150.0);

        str = _str;
        box.size.x = char_width * str.size();
        box.size.y = char_height;

        visibility.set_bitmap(box.size.x, box.size.y);
        Bitmap& str_bitmap = *visibility.value.bitmap;

        for(uint i = 0; i < str.size(); i++)
        {
            // Bitmap bmp_letter = get_char_bitmap(str[i]).scale(size_factor);
            Bitmap bmp_letter = get_char_bitmap_12x23(str[i]);
            str_bitmap.paste2(bmp_letter, {(double)i*char_width, 0.0});

            // Paste tests
            if(false)
            {
                str_bitmap.paste2(bmp_letter, {(double)i*char_width-100, -10.0});
                str_bitmap.paste2(bmp_letter, {(double)i*char_width, 20.0});
                str_bitmap.paste2(bmp_letter, {(double)i*char_width+20, 0.0});
            }
        }

    }


    /* Sets the tag to be the correct value and initializes the memory */
    void set(UINodeDataManager::Type _type)
    {
        data_manager.node_type = _type;
        void* data_ptr = (void*)data_manager.data;

        switch (data_manager.node_type)
        {
        case UINodeDataManager::Type::None:
            // UINodeDataBase* base_ptr = (UINodeDataBase*) data_ptr;
            // *base_ptr = UINodeDataBase();
            (*(UINodeDataNone*)data_ptr) = UINodeDataNone();
            // data_ptr = (UINodeDataBase*)(UINodeDataBase());
            // new(data_ptr) UINodeDataBase();
            break;
        case UINodeDataManager::Type::Label:
            (*(UINodeDataLabel*)data_ptr) = UINodeDataLabel();
            break;

        default:
            break;
        }
    }


    void unset()
    {
        void* data_ptr = (void*)data_manager.data;

        switch (data_manager.node_type)
        {
        case UINodeDataManager::Type::None:
            (*(UINodeDataNone*)data_ptr).~UINodeDataNone();
            break;
        case UINodeDataManager::Type::Label:
            (*(UINodeDataLabel*)data_ptr).~UINodeDataLabel();
            break;

        default:
            break;
        }

        data_manager.node_type = UINodeDataManager::Type::None;
    }

    void set_label(Str str = "label")
    {
        set(UINodeDataManager::Type::Label);
        UINodeDataLabel& label = data_manager.get_label();
        label.str = str;
        set_str(str);
        event_callback = UI_CALLBACK_CAST ui_node_data_label_callback;
    }

};

// enum class UINodeType
// {
//     Base,
//     Label,
//     Button,
// };

// UINodeType extend
// {
//     asdf,
//     fdsa,
// };

// UINodeType::asdf;

// template <typename T>
// struct UINodeTyped : public UINode
// {
//     UINodeType nodetype;
//     // T value;

//     bool is(UINodeType _node_type)
//     {
//         return nodetype == _node_type ? true : false;
//     }
// };



