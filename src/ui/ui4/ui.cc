

#include <cstdlib>

#include "lib/arr.hh"
#include "lib/bitmap.hh"
#include "lib/llist.hh"

#include "math/vecmat.hh"

#include "io/hid/input.hh"
#include "io/bmp2/BMP.hh"

#include "ui_box.hh"

#include "ui/ui4/ui.hh"





UINode* UI::new_node(UINode* _parent)
{
    UINode* child = allocator.new_node();

    *child = UINode(); // initialize memory to prevent garbage data

    child->parent = _parent;
    child->box.pos = _parent->box.pos;
    child->box.size = {10, 10};

    _parent->children.push_back(child);

    return child;
}


void UI::delete_node_descendants(UINode* _node)
{

    for(uint i = 0; i < _node->children.count(); i++)
    {
        UINode* child = _node->children[i];
        if(child->children.count() > 0)
        {
            delete_node_descendants(child);
        }
        
        allocator.delete_node(child);
    }

    _node->children.clear();

    return;
}




void UI::process_user_input(HID::Input _user_input, void* _data)
{
    UIEvent ui_event;
    ui_event.set_hid(_user_input);

    if(_user_input.is_mouse_move())
        current_pointer_pos = _user_input.data.move.new_pos;

    // UINode* event_target = nullptr;
    // UIEventReturn event_return;

    
    if(current_grab_target != nullptr) // Short circuit event handling when grabbing a node
    {
        ui_event.target_is_grabbed = true;

        current_grab_target->trigger_ui_event(ui_event, _data);
        
        if(_user_input.is_mouse_release())
            current_grab_target = nullptr;

        return;
    }


    if(_user_input.type == HID::UserInputType::MouseMove)
    {
        UINode* new_hover_target = get_current_pointer_target();
        bool hover_target_changed = new_hover_target != current_hover_target;

        if(!hover_target_changed) // only trigger callbacks when a change in target took place!
        {
            if(current_hover_target != nullptr)
                current_hover_target->trigger_ui_event(ui_event, _data);
        }
        else if(hover_target_changed)
        {
            bool current_hover_target_exists = current_hover_target != nullptr;
            
            // unhover old target
            if(current_hover_target_exists && hover_target_changed)
            {
                current_hover_target->trigger_ui_event(ui_event, _data); // Process the move-event BEFORE EXITING entering
                ui_event.type = UIEvent::mouse_exit;
                current_hover_target->trigger_ui_event(ui_event, _data);
            }

            // hover new target
            if(new_hover_target != nullptr)
            {
                ui_event.type = UIEvent::mouse_enter;
                new_hover_target->trigger_ui_event(ui_event, _data);
                // Process a move-event AFTER entering
                ui_event.set_hid(_user_input);
                new_hover_target->trigger_ui_event(ui_event, _data);
            }

            current_hover_target = new_hover_target;
        }
    }
    else if(_user_input.type == HID::UserInputType::MouseClick)
    {
        UINode* new_click_target = get_current_pointer_target();
        // event_target = get_current_pointer_target();

        // Try to click new target
        if(new_click_target != nullptr)
        {
            UIEventReturn return_value = new_click_target->trigger_ui_event(ui_event, _data);

            if(return_value.type == UIEventReturn::node_keyboard_grab)
                current_keyboard_target = new_click_target;
        }
        current_grab_target = new_click_target;
    }
    else if(_user_input.type == HID::UserInputType::KeyInput)
    {
        if(current_keyboard_target != nullptr)
            current_keyboard_target->trigger_ui_event(ui_event, _data);
    }
    else if(_user_input.type == HID::UserInputType::ScrollInput)
    {
        if(current_hover_target != nullptr)
            current_hover_target->trigger_ui_event(ui_event, _data);
    }

}



UINode* UI::get_element_at_pos(d2 _pointer_pos)
{
    // UINode& node = nodes.back()->value;
    if(root.box.contains(_pointer_pos))
        return &root;
    
    return nullptr;
}


UINode* UI::get_current_pointer_target()
{
    if(!root.box.contains(current_pointer_pos))
        return nullptr;
    
    UINode* matched_node = search_tree(&root);
    
    return matched_node;
}


bool UI::contains_pointer(UINode* _node)
{
    return _node->box.contains(current_pointer_pos);
}

UINode* UI::search_tree(UINode* _node)
{
    for(uint i = 0; i < _node->children.count(); i++)
    {
        if(contains_pointer(_node->children[i]))
        {
            return search_tree(_node->children[i]);
        }
    }

    return _node;
}