//
// Created by astro on 4/28/2024.
//

#ifndef JADE_RESERVATIONBLOCK_H
#define JADE_RESERVATIONBLOCK_H

#include <gtkmm.h>
#include "backend/Model.h"
#include "backend/Reservation.h"

class ReservationBlock : public Gtk::Box {
public:
    ReservationBlock(Reservation res);
    virtual ~ReservationBlock();

private:
    int m_nsid;
    int m_userId;

    Gtk::Label m_titleLabel;
    Gtk::Label m_timeLabel;
    Gtk::Button m_reviewButton;
    Gtk::Entry m_reviewEntry;
    Gtk::RadioButton m_star1;
    Gtk::RadioButton m_star2;
    Gtk::RadioButton m_star3;
    Gtk::RadioButton m_star4;
    Gtk::RadioButton m_star5;
    Gtk::ButtonBox m_stars;

    Gtk::Label m_successLabel;
    void uploadReview();

    NappingSpot *napspot;

};


#endif //JADE_RESERVATIONBLOCK_H
