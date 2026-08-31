/**
 * This class contains all tab instantiation used for the website
 * @author Imaan Ali
 * @author Jasmina Frederico
 * @author Gia Mazza
 * @author Jasmine Williams
 */
#include "HomePage.h"

/**
 * Constructor for HomePage objects
 * This creates the model and initializes all of the notebook tabs
 */
HomePage::HomePage() :
        m_VBox     (Gtk::ORIENTATION_VERTICAL) {

    // Init user ID as 0
    accID = 0;
    m = new Model();

    set_title("Napsters Home");

    set_default_size(1200, 600);

    // configure the notebook
    m_Notebook.set_border_width(10);

    //Add the Notebook, with the Quit button underneath.
    m_VBox.pack_start(m_Notebook);

    //all the tabs that are used throughout the website
    initialize_tab1();
    initialize_tab2();
    initialize_tab4();
    initialize_tab5();

    // Connect the page switch signal handler to the notebook.
    m_Notebook.signal_switch_page().connect(
            sigc::mem_fun(*this, &HomePage::on_notebook_switch_page) );

    // Add the primary container to the Window, and endure everything is shown.
    add(m_VBox);
    show_all_children();

}

/**
 * Homepage tab: where all the napping spots are listed, ready to be booked
 */
void HomePage::initialize_tab1() {
    m_Label1.set_margin_top(10);
    m_Label1.set_text("Napsters Home");

    tab_box_1.pack_start(m_Label1,Gtk::PACK_SHRINK);
    tab_box_1.pack_start(m_loadSpotsButton,Gtk::PACK_SHRINK);
    m_loadSpotsButton.set_label("Load Napping Spots");
    m_loadSpotsButton.set_margin_left(500);
    m_loadSpotsButton.set_margin_right(500);
    m_loadSpotsButton.set_margin_top(10);
    m_loadSpotsButton.set_margin_bottom(10);
    m_loadSpotsButton.signal_clicked().connect(sigc::mem_fun(*this,&HomePage::populateNapSpotBlocks));

    //populate NapSpotBlocks in the Home tab
    populateNapSpotBlocks();

    m_Notebook.append_page(m_spots_view, "Home");
}

/**
 * Shows all of the nap spot blocks on tab 1
 */
void HomePage::populateNapSpotBlocks() {
    // Removes old spots to repopulate
    if (!m_NapSpotBlocks.empty()) {
        for (auto block : m_NapSpotBlocks) {
            tab_box_1.remove(*block);
        }
        m_NapSpotBlocks.clear();
    }

    if (accID != 0) {
        int size = m->getNumNapSpots();
        for (int i = 1; i < size+1; i++) {
            m_NapSpotBlocks.push_back(new NapSpotBlock(i,accID));
        }
    }

    tab_box_1.set_orientation(Gtk::ORIENTATION_VERTICAL);
    // Add NapSpotBlock widgets to the tab box
    for (auto block : m_NapSpotBlocks) {
        tab_box_1.pack_start(*block, Gtk::PACK_SHRINK);
    }
    m_spots_view.add(tab_box_1);
    m_spots_view.show_all_children();
}

/**
 * Removes all of the nap spot blocks from tab 1
 */
void HomePage::clearNapSpotBlocks() {
    //clears NapSpotBlocks vector and delete instances
    for (auto block : m_NapSpotBlocks) {
        delete block;
    }
    m_NapSpotBlocks.clear();
}

/**
 * Shows all of the reservations on tab 5
 */
void HomePage::populateReservations() {
    // Removes old spots to repopulate
    if (!m_ReservationBlocks.empty()) {
        for (auto block : m_ReservationBlocks) {
            tab_box_5.remove(*block);
        }
        m_ReservationBlocks.clear();
    }

    m_loadResButton.set_visible(true);

    if (accID != 0) {
        std::vector<int> ids = m->getReservationIDs();

        if (!ids.empty()) {
            for (int i : ids) {
                m_ReservationBlocks.push_back(new ReservationBlock(m->getReservation(i)));
            }
        }
    }

    // Add NapSpotBlock widgets to the tab box
    for (auto block : m_ReservationBlocks) {
        tab_box_5.pack_start(*block, Gtk::PACK_SHRINK);
    }

    tab_box_5.show_all_children();
}

/**
 * Sets up and adds the upload napping spot tab to the GTK Notebook
 */
void HomePage::initialize_tab2() {
    m_Label3.set_text("Fill in the requested information to upload your napping spot to Napsters!");
    m_Notebook.append_page(tab_box_3, "Upload a Napping Spot");

    m_Label3.set_margin_top(5);

    // Title input label
    m_titleInputLabel.set_text("Title of Napping Spot");
    m_titleInputLabel.set_margin_right(400);
    m_titleInputLabel.set_margin_left(400);

    // title input information
    m_titleInput.set_placeholder_text("Use a descriptive title!");
    m_titleInput.set_max_length(75);
    m_titleInput.set_text("");
    m_titleInput.select_region(0, m_titleInput.get_text_length());
    m_titleInput.set_margin_bottom(10);
    m_titleInput.set_margin_left(400);
    m_titleInput.set_margin_right(400);

    // Desc input label
    m_descInputLabel.set_text("Description (Max 500 chars)");
    m_descInputLabel.set_margin_top(10);
    m_descInputLabel.set_margin_right(400);
    m_descInputLabel.set_margin_left(400);

    // description input information
    m_descInput.set_max_length(500);
    m_descInput.set_placeholder_text("Provide details about your napping spot!");
    m_descInput.select_region(0, m_descInput.get_text_length());
    m_descInput.set_margin_bottom(10);
    m_descInput.set_margin_right(400);
    m_descInput.set_margin_left(400);

    // Img input label
    m_imgInputLabel.set_text("Image URL");
    m_imgInputLabel.set_margin_top(20);
    m_imgInputLabel.set_margin_right(400);
    m_imgInputLabel.set_margin_left(400);

    m_hashtagsLabel.set_text("Choose #Hashtags for your Nap Spot");
    m_hashtagsLabel.set_margin_top(30);

    // hashtag buttons
    m_quietButton.set_label("Quiet");
    m_noisyButton.set_label("Noisy");
    m_allergyButton.set_label("Allergy-Friendly");
    m_dogsButton.set_label("Dogs Only");
    m_catsButton.set_label("Cats Only");
    m_sunButton.set_label("Sunny");

    m_hashtags.set_orientation(Gtk::ORIENTATION_HORIZONTAL);
    m_hashtags.set_margin_top(10);
    m_hashtags.set_margin_right(120);
    m_hashtags.set_margin_left(120);
    m_hashtags.pack_start(m_quietButton,Gtk::PACK_SHRINK);
    m_hashtags.pack_start(m_noisyButton,Gtk::PACK_SHRINK);
    m_hashtags.pack_start(m_allergyButton,Gtk::PACK_SHRINK);
    m_hashtags.pack_start(m_dogsButton,Gtk::PACK_SHRINK);
    m_hashtags.pack_start(m_catsButton,Gtk::PACK_SHRINK);
    m_hashtags.pack_start(m_sunButton, Gtk::PACK_SHRINK);

    // set images for inside and outside options
    m_house_img.set("../house.png");
    m_nature_img.set("../nature.jpeg");

    // inside and outside hashtags section
    m_imgHashtagLabel.set_text("Is your Nap Spot inside or outside?");
    m_imgHashtagLabel.set_margin_top(30);

    // inside and outside radio buttons
    m_insideButton.set_image(m_house_img);
    m_outsideButton.set_image(m_nature_img);
    m_insideButton.join_group(m_outsideButton);

    m_inOrOut.set_orientation(Gtk::ORIENTATION_HORIZONTAL);
    m_inOrOut.set_margin_top(10);
    m_inOrOut.set_margin_right(200);
    m_inOrOut.set_margin_left(200);
    m_inOrOut.pack_start(m_insideButton,Gtk::PACK_SHRINK);
    m_inOrOut.pack_start(m_outsideButton,Gtk::PACK_SHRINK);

    // upload button
    m_uploadSubmit.set_label("Upload!");
    m_uploadSubmit.set_margin_left(500);
    m_uploadSubmit.set_margin_right(500);
    m_uploadSubmit.set_margin_top(50);
    m_uploadSubmit.set_margin_bottom(20);
    m_uploadSubmit.signal_clicked().connect(sigc::mem_fun(*this,&HomePage::modelUploadNapSpot));

    // set up the box for the page
    m_uploadBox.set_margin_left(50);
    m_uploadBox.set_margin_right(50);
    m_uploadBox.set_margin_top(50);
    m_uploadBox.property_spacing();

    m_uploadBox.set_orientation(Gtk::ORIENTATION_VERTICAL);

    // put all tab elements into the upload box
    m_uploadBox.pack_start(m_Label3);
    m_uploadBox.pack_start(m_titleInputLabel,Gtk::PACK_SHRINK);
    m_uploadBox.pack_start(m_titleInput,Gtk::PACK_SHRINK);
    m_uploadBox.pack_start(m_descInputLabel,Gtk::PACK_SHRINK);
    m_uploadBox.pack_start(m_descInput,Gtk::PACK_SHRINK);
    m_uploadBox.pack_start(m_hashtagsLabel,Gtk::PACK_SHRINK);
    m_uploadBox.pack_start(m_hashtags,Gtk::PACK_SHRINK);
    m_uploadBox.pack_start(m_imgHashtagLabel,Gtk::PACK_SHRINK);
    m_uploadBox.pack_start(m_inOrOut,Gtk::PACK_SHRINK);
    m_uploadBox.pack_start(m_uploadSubmit,Gtk::PACK_SHRINK);
    m_uploadBox.pack_start(m_uploadSuccessLabel,Gtk::PACK_SHRINK);
    tab_box_3.pack_start(m_uploadBox);
}

/**
 * A page only viewable when user is logged in, allows the user to change their account settings
 */
void HomePage::initialize_tab4() {
    m_Notebook.append_page(tab_box_6, "Settings");
    m_Label6.set_text("Welcome to Settings, "+loggedUser+"!");

    tab_box_6.pack_start(m_Label6,Gtk::PACK_SHRINK);
    m_Label6.set_margin_top(20);

    // profile button
    m_profile.set_label("My Profile");
    m_profile.set_margin_right(400);
    m_profile.set_margin_left(400);
    m_profile.set_margin_top(20);
    m_profile.set_margin_bottom(20);
    m_profile.signal_clicked().connect(sigc::mem_fun(*this, &HomePage::modelProfile));

    // connections button
    m_connections.set_label("My Connections");
    m_connections.set_margin_right(400);
    m_connections.set_margin_left(400);
    m_connections.set_margin_top(20);
    m_connections.set_margin_bottom(20);
    m_connections.signal_clicked().connect(sigc::mem_fun(*this, &HomePage::modelConnections));

    // logout button
    m_logout.set_label("Logout");
    m_logout.set_margin_right(400);
    m_logout.set_margin_left(400);
    m_logout.set_margin_top(20);
    m_logout.set_margin_bottom(20);
    m_logout.signal_clicked().connect(sigc::mem_fun(*this, &HomePage::modelLogout));

    //box that has settings the buttons, margin increase makes it smaller
    m_settingsBox.set_margin_left(50);
    m_settingsBox.set_margin_right(50);
    m_settingsBox.property_spacing();
    m_settingsBox.set_orientation(Gtk::ORIENTATION_VERTICAL);

    //box with the connections properties
    m_connectionsBox.set_margin_left(50);
    m_connectionsBox.set_margin_right(50);
    m_connectionsBox.property_spacing();
    m_connectionsBox.set_orientation(Gtk::ORIENTATION_VERTICAL);

    m_ownerUsername.set_max_length(50);
    m_ownerUsername.select_region(0, m_ownerUsername.get_text_length());
    m_ownerUsername.set_margin_left(400);
    m_ownerUsername.set_margin_right(400);

    //puts on screen
    m_settingsBox.pack_start(m_profile,Gtk::PACK_SHRINK);
    m_settingsBox.pack_start(m_connections,Gtk::PACK_SHRINK);
    m_settingsBox.pack_start(m_logout,Gtk::PACK_SHRINK);
    tab_box_6.pack_start(m_settingsBox);
}

/**
 * Reservation Page shows a user's reservations
 */
void HomePage::initialize_tab5() {
    m_Label5.set_margin_top(10);
    m_Label5.set_text("My Reservations");

    tab_box_5.pack_start(m_Label5,Gtk::PACK_SHRINK);

    m_loadResButton.set_label("Load Reservations");
    m_loadResButton.set_margin_left(500);
    m_loadResButton.set_margin_right(500);
    m_loadResButton.set_margin_top(10);
    m_loadResButton.set_margin_bottom(10);
    m_loadResButton.signal_clicked().connect(sigc::mem_fun(*this,&HomePage::populateReservations));
    tab_box_5.pack_start(m_loadResButton,Gtk::PACK_SHRINK);
    m_loadResButton.set_visible(false);

    tab_box_5.set_orientation(Gtk::ORIENTATION_VERTICAL);

    m_res_view.add(tab_box_5);
    m_res_view.show_all_children();

    m_Notebook.append_page(m_res_view, "My Reservations");
}

//if this method does nothing, why do we have it?
void HomePage::on_notebook_switch_page(Gtk::Widget* page, guint page_num) {}

////////////////////////////////////////////////////////////////////////////////////////MODEL CONNECTIONS
/**
 * Sends napping spot data input to backend and switches to home page if logged in.
 */
void HomePage::modelUploadNapSpot() {
    if (m_titleInput.get_text().empty()){
        //shows an error message, indicating that the title is required
        Gtk::MessageDialog dialog(*this, "Error", false, Gtk::MESSAGE_ERROR, Gtk::BUTTONS_OK, true);
        dialog.set_secondary_text("Please fill in the title of the napping spot.");
        dialog.run();
        return;
    }

    if (m_descInput.get_text().empty()){
        //shows an error message, indicating that the title is required
        Gtk::MessageDialog dialog(*this, "Error", false, Gtk::MESSAGE_ERROR, Gtk::BUTTONS_OK, true);
        dialog.set_secondary_text("Please fill in the description of the napping spot.");
        dialog.run();
        return;
    }
    std::string title = m_titleInput.get_text();
    std::string desc = m_descInput.get_text();
    int isQuiet = m_quietButton.get_active();
    int isNoisy = m_noisyButton.get_active();
    int allergy = m_allergyButton.get_active();
    int cats = m_catsButton.get_active();
    int dogs = m_dogsButton.get_active();
    int inside = m_insideButton.get_active();
    int outside = m_outsideButton.get_active();

    // If able to upload nap spot, changes label at the bottom of upload page
    // Image url is blank for now
    if (m->upload_nap_spot(title,"",desc,isQuiet,isNoisy,allergy,dogs, cats,inside,outside)) {
        m_uploadSuccessLabel.set_text("Your nap spot has been uploaded!");
        populateNapSpotBlocks();
    }
    // Should catch any errors with upload e.g. not being logged in
    else {
        m_uploadSuccessLabel.set_text("There was an issue uploading your nap spot.");
    }
}

/**
 * Calls the Model to log the user in
 * @param user the username of the account trying to log in
 * @param pass password of the account trying to log in
 * @return true if login was successful, false if not
 */
bool HomePage::modelLogin(const std::string &user, const std::string &pass) {
    loggedUser=user;
    if (m->login(user,pass)) {
        accID = m->accGetID();
        populateNapSpotBlocks();
        populateReservations();
        return true;
    }
    return false;
}

/**
 * Checks if the user is currently logged in
 * @return true if logged in, false if not
 */
bool HomePage::isLoggedIn() {
    return m->isLoggedIn();
}
/**
 * Displays and allows the user to edit information about their profile
 */
void HomePage::modelProfile(){
    auto appP = Gtk::Application::create(b, reinterpret_cast<char **&>(d),
                                         "edu.lafayette.napsters");
    Gtk::Window window;
    // Launches new app
    window.set_title("My Profile");
    window.set_default_size(400, 400);

    Gtk::Label userData;
    userData.set_text(m->show(loggedUser));
    userData.set_margin_top(21);

    Gtk::Label dataLabel;
    dataLabel.set_text("User ID | Type | Username | Password | Connection ID");
    dataLabel.set_margin_top(20);
    Gtk::Box userBox;
    userBox.property_spacing();
    userBox.set_orientation(Gtk::ORIENTATION_VERTICAL);
    userBox.pack_start(dataLabel);
    userBox.pack_start(userData);
    window.add(userBox);
    window.show_all_children();
    appP->run(window);
}
/**
 * Displays a connection allows transferral in the back end given front-end data
 */
void HomePage::modelConnections() {
    auto appC =
            Gtk::Application::create(b, reinterpret_cast<char **&>(d),
                                     "edu.lafayette.napsters");
    Gtk::Window window;
    // Launches new app
    window.set_title("My Connections");
    window.set_default_size(400, 400);
  
    Gtk::Label cLabel;
    cLabel.set_text("You are currently connected to: @"+m->retrieve(loggedUser));
    cLabel.set_margin_top(20);

    Gtk::Label changeLabel;
    changeLabel.set_text("Please submit below who you would like to transfer connections with:");
    changeLabel.set_margin_top(30);

    Gtk::Entry transferral;
    transferral.set_max_length(50);
    transferral.set_placeholder_text("@username");
    transferral.select_region(0, transferral.get_text_length());
    transferral.set_margin_bottom(10);
    transferral.set_margin_right(400);
    transferral.set_margin_left(400);
    transfer = transferral.get_text();

    submitButton.set_label("Submit!");
    submitButton.set_margin_left(500);
    submitButton.set_margin_right(500);
    submitButton.set_margin_top(50);
    submitButton.set_margin_bottom(20);
    //submitButton.signal_clicked().connect(sigc::mem_fun(*this,&HomePage::modelTransfer()));
    //why isnt this button WORKING!!!
    userBox.property_spacing();
    userBox.set_orientation(Gtk::ORIENTATION_VERTICAL);
    userBox.pack_start(cLabel);
    userBox.pack_start(changeLabel);
    userBox.pack_start(transferral);
    userBox.pack_start(submitButton);
    window.add(userBox);
    window.show_all_children();
    appC->run(window);
}

/**
 * returns the connection of the current logged user
 */
 void HomePage:: modelTransfer(){
    m->transfer(loggedUser,m->retrieve(loggedUser),transfer);
 }

/**
 * Closes Napsters
 */
void HomePage::modelLogout(){
    set_visible(false);
}

/**
 * Destructor
 */
HomePage::~HomePage() {
    //clear NapSpotBlocks
    clearNapSpotBlocks();
    delete m;
}

/**
 * Calls the model create account method to create an account for a new user
 * @param type pet or pet owner
 * @param user username
 * @param pass password
 * @return true if account was successfully created, false if not
 */
bool HomePage::modelCreateAcc(const string &type, const string &user, const string &pass) {
    if(m->create_acc(type,user,pass)) {
        accID = m->accGetID();
        populateNapSpotBlocks();
        populateReservations();
        return true;
    }
    return false;
}
