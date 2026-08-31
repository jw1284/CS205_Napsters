#ifndef JADE_HOMEPAGE_H
#define JADE_HOMEPAGE_H

#include <gtkmm.h>
#include "backend/Model.h"
#include "UploadReviewPage.h"
#include "NapSpotBlock.h"
#include "ui/ReservationBlock.h"
static int b;
static char *d;

/**
 * @class HomePage
 * @brief Represents the main UI for napsters
 */
class HomePage : public Gtk::Window {
public:
    // CONSTRUCTORS AND DESTRUCTORS
    HomePage();

    virtual ~HomePage();

    //Child widgets:
    Gtk::Box m_VBox;
    Gtk::Notebook m_Notebook;
    Gtk::ScrolledWindow m_spots_view;
    Gtk::ScrolledWindow m_res_view;

    // Tab 1: Home
    Gtk::Box tab_box_1;
    Gtk::Label m_Label1;
    Gtk::Button m_loadSpotsButton;

    // Tab 3: Upload
    Gtk::Box tab_box_3;
    Gtk::Label m_Label3;

    // Upload Form buttons and entry
    Gtk::Box m_uploadBox;
    Gtk::Label m_titleInputLabel;
    Gtk::Entry m_titleInput;
    Gtk::Label m_descInputLabel;
    Gtk::Entry m_descInput; // desc = description
    Gtk::Label m_imgInputLabel;
    Gtk::Entry m_imgInput; // img = image
    Gtk::Button m_uploadSubmit;
    Gtk::Label m_uploadSuccessLabel;
    Gtk::Label m_hashtagsLabel;
    Gtk::ButtonBox m_hashtags;
    Gtk::CheckButton m_quietButton;
    Gtk::CheckButton m_noisyButton;
    Gtk::CheckButton m_allergyButton;
    Gtk::CheckButton m_dogsButton;
    Gtk::CheckButton m_catsButton;
    Gtk::CheckButton m_sunButton;
    Gtk::CheckButton m_darkButton;

    // Inside vs Outside Variables
    Gtk::Label m_imgHashtagLabel;
    Gtk::RadioButton m_insideButton;
    Gtk::RadioButton m_outsideButton;
    Gtk::ButtonBox m_inOrOut;
    Gtk::Image m_house_img;
    Gtk::Image m_nature_img;

    UploadReviewPage m_UploadReviewPage; // Include an instance of UploadReviewPage

    // Tab 6: Settings
    Gtk::VBox      tab_box_6;
    Gtk::Label     m_Label6;

    // settings buttons and labels
    Gtk::Box m_settingsBox;
    Gtk::Box m_connectionsBox;
    Gtk::Button m_profile;
    Gtk::Button m_connections;
    Gtk::Button m_myHistory;
    Gtk::Button m_logout;
    Gtk::Label m_ownerUserLabel;
    Gtk::Entry m_ownerUsername;
    Gtk::Label m_connectSuccessLabel;

    // Tab 5: reservations
    Gtk::Box tab_box_5;
    Gtk::Label m_Label5;
    Gtk::Button m_loadResButton;
    Gtk::Entry user;
    Gtk::Label uLabel;
    Gtk::Button find;
    Gtk::Box userBox;
    Gtk::Label cLabel;

    //functions for initializing tabs and the UI ev
    void initialize_tab1();// home
    void initialize_tab2();// upload a nap spot
    void initialize_tab4();// acc settings ( visible for now)
    void initialize_tab5();// my reservations
    void on_notebook_switch_page(Gtk::Widget* page, guint page_num);

    // Upload to DB
    void modelUploadNapSpot();
    void modelLogout();
    void modelConnections();
    void modelTransfer();
    void modelProfile();
    void modelHistory();
    bool modelLogin(std::string const& user,std::string const& pass);
    void setLoggedUser(string lu);
    bool isLoggedIn();
    bool modelCreateAcc(std::string const& type,std::string const& user,std::string const& pass);

    string loggedUser = "tested";
    string transfer;
    Gtk::Button submitButton;
private:
    Model *m;

    //adding a vector to store NapSpotBlock instances
    std::vector<NapSpotBlock*> m_NapSpotBlocks;

    // Function to populate NapSpotBlocks
    void populateNapSpotBlocks();

    // Function to clear NapSpotBlocks
    void clearNapSpotBlocks();

    void populateReservations();
    std::vector<ReservationBlock*> m_ReservationBlocks;

    int accID;
};


#endif //JADE_HOMEPAGE_H
