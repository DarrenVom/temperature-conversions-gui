#pragma once

#include <wx/gbsizer.h>
#include <wx/tglbtn.h>
#include <wx/wx.h>

class MyFrame1 : public wxFrame
{
public:
    MyFrame1(
        wxWindow* parent,
        wxWindowID id = wxID_ANY,
        const wxString& title = _("Conversion"),
        const wxPoint& pos = wxDefaultPosition,
        const wxSize& size = wxSize(500, 300),
        long style = wxDEFAULT_FRAME_STYLE | wxTAB_TRAVERSAL);

    ~MyFrame1() override = default;

private:
    void OnConvert(wxCommandEvent& event);

    wxButton* convert_button;
    wxTextCtrl* m_listBox1;
    wxChoice* m_choice2;
    wxListBox* m_listBox2;

    wxMenuBar* m_menubar1;
    wxMenu* m_menu1;
    wxMenu* m_menu2;
};

MyFrame1::MyFrame1(
    wxWindow* parent,
    wxWindowID id,
    const wxString& title,
    const wxPoint& pos,
    const wxSize& size,
    long style)
    : wxFrame(parent, id, title, pos, size, style)
{
    SetSizeHints(wxDefaultSize, wxDefaultSize);

    auto* layout = new wxGridBagSizer(0, 0);
    layout->SetFlexibleDirection(wxBOTH);
    layout->SetNonFlexibleGrowMode(wxFLEX_GROWMODE_SPECIFIED);

    convert_button = new wxButton(
        this, wxID_ANY, _("Convert"), wxPoint(-1, -1), wxSize(100, -1), 0);
    convert_button->Bind(wxEVT_BUTTON, &MyFrame1::OnConvert, this);
    layout->Add(convert_button, wxGBPosition(1, 0), wxGBSpan(1, 1), wxALL, 5);

    m_listBox1 = new wxTextCtrl(
        this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxSize(250, -1), 0);
    m_listBox1->SetToolTip(_("Enter Numbers Here"));
    layout->Add(m_listBox1, wxGBPosition(1, 10), wxGBSpan(1, 1), wxALL, 5);

    wxString conversionChoices[] = {
        _("Fahrenheit to Celcius"),
        _("Celcius to Fahrenheit"),
        _("Fahrenheit to Kelvin")
    };
    const int conversionChoiceCount = sizeof(conversionChoices) / sizeof(conversionChoices[0]);
    m_choice2 = new wxChoice(
        this,
        wxID_ANY,
        wxDefaultPosition,
        wxSize(100, -1),
        conversionChoiceCount,
        conversionChoices,
        0);
    m_choice2->SetSelection(2);
    layout->Add(m_choice2, wxGBPosition(2, 0), wxGBSpan(1, 1), wxALL, 5);

    m_listBox2 = new wxListBox(
        this,
        wxID_ANY,
        wxDefaultPosition,
        wxSize(250, -1),
        0,
        nullptr,
        wxLB_HSCROLL | wxHSCROLL);
    m_listBox2->Append(_("Output:"));
    m_listBox2->Enable(false);
    layout->Add(m_listBox2, wxGBPosition(3, 10), wxGBSpan(1, 1), wxALL, 5);

    SetSizer(layout);
    Layout();

    m_menubar1 = new wxMenuBar(0);

    m_menu1 = new wxMenu();
    m_menu1->Append(new wxMenuItem(
        m_menu1, wxID_ANY, _("Application"), wxEmptyString, wxITEM_NORMAL));
    m_menu1->Append(new wxMenuItem(
        m_menu1, wxID_ANY, _("Version"), wxEmptyString, wxITEM_NORMAL));
    m_menu1->Append(new wxMenuItem(
        m_menu1, wxID_ANY, _("Date Written"), wxEmptyString, wxITEM_NORMAL));
    m_menubar1->Append(m_menu1, _("About"));

    m_menu2 = new wxMenu();
    m_menu2->Append(new wxMenuItem(
        m_menu2, wxID_ANY, _("Manual"), wxEmptyString, wxITEM_NORMAL));
    m_menubar1->Append(m_menu2, _("Help"));

    SetMenuBar(m_menubar1);
    Centre(wxBOTH);

    
}

inline void MyFrame1::OnConvert(wxCommandEvent& event)
{
    double input = 0.0;
    if (!m_listBox1->GetValue().ToDouble(&input))
    {
        wxMessageBox(
            _("Enter a valid temperature."),
            _("Invalid input"),
            wxOK | wxICON_ERROR,
            this);
        return;
    }

    double result = 0.0;
    switch (m_choice2->GetSelection())
    {
    case 0:
        result = (input - 32.0) * 5.0 / 9.0;
        break;
    case 1:
        result = input * 9.0 / 5.0 + 32.0;
        break;
    case 2:
        result = (input - 32.0) * 5.0 / 9.0 + 273.15;
        break;
    default:
        wxMessageBox(
            _("Select a conversion."),
            _("Invalid selection"),
            wxOK | wxICON_ERROR,
            this);
        return;
    }

    m_listBox2->Clear();
    m_listBox2->Append(wxString::Format(_("Output: %.2f"), result));
}
