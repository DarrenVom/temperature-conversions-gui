//
//  main.cpp
//  GUI Conversion Project
//
//  Created by Darren Samora on 12/3/26.
//

#include "Graphical_User_Interface.h"

class MyApp : public wxApp
{
public:
    bool OnInit() override
    {
        auto* frame = new MyFrame1(nullptr);
        frame->Show(true);
        return true;
    }
};

wxIMPLEMENT_APP(MyApp);
