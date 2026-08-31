//
// Created by Imaan Ali on 4/17/24.
//

#ifndef JADE_NAPSPOTBLOCK_H
#define JADE_NAPSPOTBLOCK_H


#include <gtkmm.h>
#include "backend/Model.h"
#include <time.h>

/**
 * @class NapSpotBlock
 * @brief represents an individual block for each nap spot.
 */
class NapSpotBlock : public Gtk::Box {
public:
    /**
     * @brief constructor
     * @param id the ID number of the nap spot.
     * @param userId the current users ID number.
     */
    NapSpotBlock(int id, int userId);
    void reserveClicked();
    void reserveSpot();
    virtual ~NapSpotBlock();

private:
    //nap spot title
    Gtk::Label m_TitleLabel;
    //description of the nap spot
    Gtk::Label m_DescriptionLabel;
    //image for displaying the nap spot
    Gtk::Image m_Image;

    Gtk::Button m_reserveButton;
    Gtk::Button m_reserveButton2;
    Gtk::ComboBoxText m_timeDropdown;
    Gtk::Calendar m_calendar;
    Gtk::Label m_successLabel;
    Gtk::Label m_ratingLabel;
    Gtk::Label m_reviewLabel;

    int m_id;
    int m_user_id;
    NappingSpot *napspot;

    /**
     * @brief calculates the unix time based on the selected time
     * @param year
     * @param month
     * @param day
     * @param t
     * @return the unix time represneting the time and date for the rservation
     */
    int getUnixTime(int year,int month,int day,std::string t);
    int getTime(const std::string& time);
    void initTimeDropdown();

};


#endif //JADE_NAPSPOTBLOCK_H
