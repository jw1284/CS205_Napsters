#ifndef JADE_MAINAPPLICATION_H
#define JADE_MAINAPPLICATION_H

#include <gtkmm.h>
#include "backend/Model.h"
#include "ui/HomePage.h"
static int a;
static char *c;

/**
 * The main application that closes and opens windows.
 */
static auto mainApp = Gtk::Application::create(a, reinterpret_cast<char **&>(c), "edu.lafayette.napsters");

/**
 * The MainApplication class manages the opening and closing of the starting page and the home page.
 */
class MainApplication {
public:
    MainApplication();
    virtual ~MainApplication();


    void initialize_menu_bar();

    /**
     * Begins the application.
     */
    void run_app();

    /**
     * Sets up the login page.
     */
    void initialize_login_page();

    /**
     * Sets up the create account page.
     */
    void initialize_create_page();

    /**
     * The Start page is a notebook containing the login and create account pages.
     */
    Gtk::Window startPage;
    Gtk::Box startPageBox;
    Gtk::Window loginPage;
    Gtk::Notebook m_Notebook;
    Gtk::MenuBar* m_MenuBar;
    Gtk::SearchEntry m_SearchEntry;


    // Login Page
    Gtk::VBox      tab_box_login;
    Gtk::Label     m_Label1;

    // Login Form buttons and entry
    Gtk::Box m_loginBox;
    Gtk::Label m_usernameLabel;
    Gtk::Label m_passwordLabel;
    Gtk::Entry m_usernameInput;
    Gtk::Entry m_passwordInput;
    Gtk::Button m_loginSubmit;
    Gtk::Label m_loggedInLabel;

    // Create account page
    Gtk::VBox      tab_box_create;
    Gtk::Label     m_Label2;

    // Create account Form buttons and entry
    Gtk::Box m_createBox;
    Gtk::Label m_createunLabel;
    Gtk::Entry m_unInput;
    Gtk::Label m_createpwLabel;
    Gtk::Entry m_pwInput;
    Gtk::Button m_createSubmit;
    Gtk::Label m_createAccountLabel;
    Gtk::RadioButton m_petButton;
    Gtk::RadioButton m_ownerButton;
    Gtk::ButtonBox radioButtons;

    // Home page - main application
    HomePage hp;

private:
    Model *model;
    /**
     * Once the user logs in, the home page is opened.
     */
    void modelLogin();
    /**
     * Once the user creates an account, the home page is opened.
     */
    void modelCreateAccount();

};


#endif //JADE_MAINAPPLICATION_H
