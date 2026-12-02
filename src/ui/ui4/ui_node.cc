#include "ui_node.hh"
#include "ui_node_label.hh"


void UINode::init()
{
    visibility.type = UINodeVisibility::COLOR;
    visibility.value.color = 0x558855FF;
}


// UINode* UINode::child_add()
// {
//     // TODO: get size of derived Node-types, e.g. label, button, etc.
//     UINode* new_node = (UINode*) malloc(sizeof(UINode));

//     *new_node = UINode(); // initialize memory to prevent garbage data
//     children.push_back(new_node);

//     new_node->parent = this;
//     new_node->box.pos = box.pos;
//     new_node->box.size = {10, 10};

//     return new_node;
// }

// UINode* UINode::child_add(UINodeType _node_type)
// {
//     size_t object_size = 0;
    
//     switch (_node_type)
//     {
//     case UINodeType::Base:
//         object_size = sizeof(UINode);
//         break;
//     case UINodeType::Label:
//         object_size = sizeof(UINodeLabel);
//         break;
    
//     default:
//         Print::ln("Unsupported type during UINode creation!");
//         break;
//     }

//     UINode* new_node = (UINode*) malloc(object_size);
//     *new_node = UINode(); // initialize memory
//     new_node->node_type = _node_type;
//     new_node->parent = this;
//     new_node->box.pos = box.pos;
//     new_node->box.size = {10, 10};

//     children.push_back(new_node);

//     return new_node;
// }


// void UINode::child_delete(UINode* node_to_delete)
// {

// }



// void UINode::delete_node_descendants()
// {
//     for(uint i = 0; i < this->children.count(); i++)
//     {
//         UINode* child = this->children[i];
//         if(child->children.count() > 0)
//         {
//             child->delete_node_descendants();
//         }

//         // free(child);
//         // allocator.delete_node(child);
//     }

//     children.clear();

//     return;
// }





