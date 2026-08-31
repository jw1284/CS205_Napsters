/**
 * The Reservation Block class contains all of the information and methods associated with a reservation
 *
 * @author Jasmina F
 */

#include "ReservationBlock.h"

/**
 * Constructor for ReservationBlock objects
 * @param res the reservation to make a block for
 */
ReservationBlock::ReservationBlock(Reservation res) {
    m_nsid = res.getNapSpotID();
    m_userId = res.getUserID();
    m_titleLabel.set_label(res.getTitle());
    m_timeLabel.set_label(res.getStrDate());
    pack_start(m_titleLabel);
    pack_start(m_timeLabel);

    m_reviewButton.set_label("Leave a Review");
    m_reviewButton.signal_clicked().connect(sigc::mem_fun(*this,&ReservationBlock::uploadReview));
    m_reviewButton.set_margin_right(350);
    m_reviewButton.set_margin_left(350);

    // 5-star rating system
    m_star1.set_label("1");
    m_star1.join_group(m_star2);
    m_star1.join_group(m_star3);
    m_star1.join_group(m_star4);
    m_star1.join_group(m_star5);
    m_star2.set_label("2");
    m_star2.join_group(m_star1);
    m_star2.join_group(m_star3);
    m_star2.join_group(m_star4);
    m_star2.join_group(m_star5);
    m_star3.set_label("3");
    m_star3.join_group(m_star1);
    m_star3.join_group(m_star2);
    m_star3.join_group(m_star4);
    m_star3.join_group(m_star5);
    m_star4.set_label("4");
    m_star4.join_group(m_star1);
    m_star4.join_group(m_star2);
    m_star4.join_group(m_star3);
    m_star4.join_group(m_star5);
    m_star5.set_label("5");
    m_star5.join_group(m_star1);
    m_star5.join_group(m_star2);
    m_star5.join_group(m_star3);
    m_star5.join_group(m_star4);

    m_stars.add(m_star1);
    m_stars.add(m_star2);
    m_stars.add(m_star3);
    m_stars.add(m_star4);
    m_stars.add(m_star5);
    m_stars.set_orientation(Gtk::ORIENTATION_HORIZONTAL);
    m_stars.set_margin_left(350);
    m_stars.set_margin_right(350);

    // text review input
    m_reviewEntry.set_max_length(50);
    m_reviewEntry.select_region(0, m_reviewEntry.get_text_length());
    m_reviewEntry.set_margin_left(300);
    m_reviewEntry.set_margin_right(300);

    pack_start(m_stars);
    pack_start(m_reviewEntry);
    pack_start(m_reviewButton);
    pack_start(m_successLabel);

    set_margin_top(50);
    set_margin_bottom(50);
    set_margin_start(50);
    set_margin_end(50);

    set_orientation(Gtk::ORIENTATION_VERTICAL);
    show_all_children();
}

/**
 * Allows a user to upload a review
 */
void ReservationBlock::uploadReview() {
    int rating = 0;
    if (m_star1.get_active())
        rating = 1;
    else if (m_star2.get_active())
        rating = 2;
    else if (m_star3.get_active())
        rating = 3;
    else if (m_star4.get_active())
        rating = 4;
    else if (m_star5.get_active())
        rating = 5;

    std::string content = m_reviewEntry.get_text();

    if (napspot->upload_review(m_userId,m_nsid,rating,content)) {
        m_successLabel.set_label("Your review has been uploaded!");
        m_reviewEntry.set_text("");
    }
    else {
        m_successLabel.set_label("There was an issue uploading your review.");
    }
}

/**
 * Destructor for ReservationBlock objects
 */
ReservationBlock::~ReservationBlock() {
    delete napspot;
}