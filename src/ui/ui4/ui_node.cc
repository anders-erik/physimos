#include "ui_node.hh"


void UINode::init()
{
    visibility.type = UINodeVisibility::COLOR;
    visibility.value.color = 0x558855FF;
}


UINode* UINode::add_child()
{
    // TODO: get size of derived Node-types, e.g. label, button, etc.
    UINode* new_node = (UINode*) malloc(sizeof(UINode));

    *new_node = UINode(); // initialize memory to prevent garbage data
    children.push_back(new_node);

    new_node->parent = this;
    new_node->box.pos = box.pos;
    new_node->box.size = {10, 10};

    return new_node;
}



void UINode::delete_node_descendants()
{
    for(uint i = 0; i < this->children.count(); i++)
    {
        UINode* child = this->children[i];
        if(child->children.count() > 0)
        {
            child->delete_node_descendants();
        }

        // free(child);
        // allocator.delete_node(child);
    }

    children.clear();

    return;
}





