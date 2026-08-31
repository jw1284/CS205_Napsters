/**
 * The Main Application class contains all tabs and methods available to the user before
 * they are logged in to Napsters
 *
 * @author Jasmina F
 * @author Gia Mazza
 * @author Imaan Ali
 * @author Jasmine Williams
 */

#include "MainApplication.h"

/**
 * Constructor for Main Application objects
 */
MainApplication::MainApplication() {
    model = new Model();

    // Setting up start page
    startPage.set_title("Napsters Home");
    startPage.set_default_size(1200, 600);
    startPageBox.pack_start(m_Notebook);
    startPage.add(startPageBox);

    //menu bar
    initialize_menu_bar();

    // notebook tabs
    initialize_login_page();
    initialize_create_page();

    startPage.show_all_children();
}

/**
 * Runs the application
 */
void MainApplication::run_app() {
    mainApp->run(startPage);
}

/**
 * Creates the header bar at the top of the application
 */
void MainApplication::initialize_menu_bar(){
    //header bar
    Gtk::HeaderBar* headerBar = new Gtk::HeaderBar();
    //Gtk::HeaderBar* headerBar = Gtk::make_managed<Gtk::HeaderBar>();

    headerBar->set_show_close_button(true);
    headerBar->set_title("Napsters Home");

    m_MenuBar = Gtk::make_managed<Gtk::MenuBar>();

    //menu items
    //Gtk::MenuItem *menuNapSpots = Gtk::make_managed<Gtk::MenuItem>("Nap Spots");
    //Gtk::MenuItem *menuReviews = Gtk::make_managed<Gtk::MenuItem>("My Reviews");

    //submenus
    Gtk::Menu *submenuNapSpots = Gtk::make_managed<Gtk::Menu>();
    Gtk::Menu *submenuReviews = Gtk::make_managed<Gtk::Menu>();

    //submenus to menu items
    //menuNapSpots->set_submenu(*submenuNapSpots);
    //menuReviews->set_submenu(*submenuReviews);

    //m_MenuBar->append(*menuNapSpots);
    //m_MenuBar->append(*menuReviews);

    headerBar->pack_start(*m_MenuBar);

    startPage.set_titlebar(*headerBar);
}

/**
 * Creates the Login Tab
 */
void MainApplication::initialize_login_page() {
    m_Label1.set_text("Enter your username and password to login to Napsters");
    m_Notebook.append_page(tab_box_login,"Login");

    tab_box_login.pack_start(m_Label1);
    m_Label1.set_margin_top(50);

    // username input
    m_usernameLabel.set_text("Username");
    m_usernameLabel.set_margin_top(20);
    m_usernameLabel.set_margin_right(400);
    m_usernameLabel.set_margin_left(400);

    m_usernameInput.set_max_length(50);
    m_usernameInput.select_region(0, m_usernameInput.get_text_length());
    m_usernameInput.set_margin_left(400);
    m_usernameInput.set_margin_right(400);

    // password input
    m_passwordLabel.set_text("Password");
    m_passwordLabel.set_margin_top(20);
    m_passwordLabel.set_margin_right(400);
    m_passwordLabel.set_margin_left(400);

    m_passwordInput.set_max_length(50);
    m_passwordInput.set_visibility(false);
    m_passwordInput.set_margin_bottom(20);
    m_passwordInput.set_margin_right(400);
    m_passwordInput.set_margin_left(400);

    // log in button
    m_loginSubmit.set_label("Login");
    m_loginSubmit.set_margin_left(500);
    m_loginSubmit.set_margin_right(500);
    m_loginSubmit.set_margin_top(50);
    m_loginSubmit.set_margin_bottom(50);
    m_loginSubmit.signal_clicked().connect(sigc::mem_fun(*this,&MainApplication::modelLogin));

    m_loginBox.set_margin_left(50);
    m_loginBox.set_margin_right(50);

    m_loginBox.property_spacing();

    m_loginBox.set_orientation(Gtk::ORIENTATION_VERTICAL);

    m_loginBox.pack_start(m_usernameLabel);
    m_loginBox.pack_start(m_usernameInput);
    m_loginBox.pack_start(m_passwordLabel);
    m_loginBox.pack_start(m_passwordInput);
    m_loginBox.pack_start(m_loginSubmit);
    tab_box_login.pack_start(m_loginBox);
    tab_box_login.pack_start(m_loggedInLabel);
}

/**
 * Creates the Create Account Tab
 */
void MainApplication::initialize_create_page() {
    m_Label2.set_text("Create a Napsters Account");
    m_Notebook.append_page(tab_box_create, "Create an Account");

    tab_box_create.pack_start(m_Label2);
    m_Label2.set_margin_top(20);

    // unsername input
    m_createunLabel.set_text("Username");
    m_createunLabel.set_margin_top(20);
    m_createunLabel.set_margin_right(400);
    m_createunLabel.set_margin_left(400);

    m_unInput.set_max_length(50);
    m_unInput.select_region(0, m_unInput.get_text_length());
    m_unInput.set_margin_left(400);
    m_unInput.set_margin_right(400);

    // password input
    m_createpwLabel.set_text("Password");
    m_createpwLabel.set_margin_top(20);
    m_createpwLabel.set_margin_right(400);
    m_createpwLabel.set_margin_left(400);

    m_pwInput.set_max_length(50);
    m_pwInput.set_visibility(false);
    m_pwInput.set_margin_bottom(20);
    m_pwInput.set_margin_right(400);
    m_pwInput.set_margin_left(400);

    // create account button
    m_createSubmit.set_label("Create Account");
    m_createSubmit.set_margin_left(500);
    m_createSubmit.set_margin_right(500);
    m_createSubmit.set_margin_top(50);
    m_createSubmit.set_margin_bottom(50);
    m_createSubmit.signal_clicked().connect(sigc::mem_fun(*this,&MainApplication::modelCreateAccount));

    m_petButton.set_label("Pet");
    m_petButton.join_group(m_ownerButton);
    m_petButton.set_margin_left(500);
    m_petButton.set_margin_right(500);
    m_petButton.set_margin_top(10);
    m_petButton.set_margin_bottom(10);

    m_ownerButton.set_label("Owner");
    m_ownerButton.set_margin_left(500);
    m_ownerButton.set_margin_right(500);
    m_ownerButton.set_margin_bottom(10);

    m_createBox.set_margin_left(50);
    m_createBox.set_margin_right(50);

    m_createBox.property_spacing();

    m_createBox.set_orientation(Gtk::ORIENTATION_VERTICAL);

    m_createBox.pack_start(m_createunLabel);
    m_createBox.pack_start(m_unInput);
    m_createBox.pack_start(m_createpwLabel);
    m_createBox.pack_start(m_pwInput);
    m_createBox.pack_start(m_petButton);
    m_createBox.pack_start(m_ownerButton);
    m_createBox.pack_start(m_createSubmit);
    tab_box_create.pack_start(m_createBox);
    tab_box_create.pack_start(m_createAccountLabel);
}

/**
 * Calls on the model to log the user in
 */
void MainApplication::modelLogin() {
    std::string username = m_usernameInput.get_text();
    std::string password = m_passwordInput.get_text();
    hp.modelLogin(username,password);
    if (hp.isLoggedIn()) {
        // Closes start page
        startPage.close();
        // Launches new app
        mainApp = Gtk::Application::create(a, reinterpret_cast<char **&>(c), "edu.lafayette.napsters");
        // Launches home page
        mainApp->run(hp);
    }
    else {
        // Could not log in
        m_loggedInLabel.set_text("Invalid username or password. Please try again.");
    }
}

/**
 * Calls on the model to create a new account
 */
void MainApplication::modelCreateAccount() {
    std::string type = "pet";
    if (m_petButton.get_active()) {
        type = "pet";
    } else if (m_ownerButton.get_active()) {
        type = "petOwner";
    }
    std::string username = m_unInput.get_text();
    std::string password = m_pwInput.get_text();
    // If able to create account, updates and personalizes label at the bottom of upload page
    if (hp.modelCreateAcc(type,username,password)) {
        // Closes start page
        startPage.close();
        // Launches new app
        mainApp = Gtk::Application::create(a, reinterpret_cast<char **&>(c), "edu.lafayette.napsters");
        // Launches home page
        mainApp->run(hp);
    }
        // catch errors - need to prevent multiple of the same account from being created
    else {
        m_createAccountLabel.set_text("There was an issue creating your account.");
    }
}

/**
 * Destructor for Main Application Objects
 */
MainApplication::~MainApplication() {
    delete model;
}