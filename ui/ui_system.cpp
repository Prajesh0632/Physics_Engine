#include "ui_system.hpp"
#include "components/button.hpp"
#include "components/dialog_box.hpp"
#include "components/text_box.hpp"

    void UiSystem::update_colors(Vertex *v, Button *butn)
    {

        if (butn->isClicked)
        {

            v->r = 1.0f;
            v->g = 0.2f;
            v->b = 0.2f;
            v->a = 0.8f;
        }

        else
        {

            if (butn->isOnHover)
            {

                v->r = 1.0f;
                v->g = 1.0f;
                v->b = 1.0f;
                v->a = 0.1f;
            }

            else
            {

                v->r = 0.1f;
                v->g = 0.1f;
                v->b = 0.1f;
                v->a = 0.1f;
            }
        }
    }


    void UiSystem::update_colors_textbox(Vertex* v, TextBox* box) {

        if(box->isOnFoucs) {
                v->r = 1.0f;
                v->g = 1.0f;
                v->b = 1.0f;
                v->a = 0.1f;
        }

        else {

                v->r = 0.1f;
                v->g = 0.1f;
                v->b = 0.1f;
                v->a = 0.1f;

        }
    }