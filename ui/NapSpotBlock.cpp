/**
 * The Nap Spot Block Class contains the information and methods pertaining to
 * the UI for a specific nap spot
 *
 * @author Gia Mazza
 * @author Jasmina Frederico
 * @author Jasmine Williams
 * @author Imaan Ali
 */

#include "NapSpotBlock.h"

#include <utility>

/**
 * Constructor for NapSpotBlock objects
 * @param id the identification number of the nap spot
 * @param userId the current user's identification number
 */
NapSpotBlock::NapSpotBlock(int id, int userId) {
    m_id = id;
    m_user_id = userId;
    napspot = new NappingSpot(id);

    // loads image from URL
    if (napspot->checkOutside(m_id) == 1) {
        m_Image.set("../nature.jpeg");
    } else if (napspot->checkInside(m_id) == 1) {
        m_Image.set("../house.png");
    }
    m_DescriptionLabel.set_label(napspot->getNapSpotDesc(m_id));
    m_TitleLabel.set_label(napspot->getNapSpotTitle(m_id));
    int ratingVal = napspot->get_avg_rating(m_id);
    std::string rating = "Average Rating: ";

    if (ratingVal == -1)
        rating += " none yet!";
    else
        rating += std::to_string(ratingVal);

    m_ratingLabel.set_label(rating);

    m_reviewLabel.set_label("Top Review: " + napspot->get_recent_review(m_id));

    // widgets
    pack_start(m_Image);
    pack_start(m_TitleLabel);
    pack_start(m_DescriptionLabel);
    pack_start(m_ratingLabel);
    pack_start(m_reviewLabel);
    m_reserveButton.set_label("Reserve");
    m_reserveButton.set_margin_left(500);
    m_reserveButton.set_margin_right(500);
    m_reserveButton.set_margin_top(10);
    m_reserveButton.set_margin_bottom(10);
    m_reserveButton.signal_clicked().connect(sigc::mem_fun(*this,&NapSpotBlock::reserveClicked));
    pack_start(m_reserveButton);

    m_reserveButton2.set_label("Reserve");
    m_reserveButton2.set_margin_left(500);
    m_reserveButton2.set_margin_right(500);
    m_reserveButton2.set_margin_top(10);
    m_reserveButton2.set_margin_bottom(10);

    initTimeDropdown();

    m_timeDropdown.set_margin_left(500);
    m_timeDropdown.set_margin_right(500);
    m_timeDropdown.set_margin_top(10);
    m_timeDropdown.set_margin_bottom(10);

    m_calendar.set_margin_left(250);
    m_calendar.set_margin_right(250);
    m_calendar.set_margin_top(10);

    set_margin_top(50);
    set_margin_bottom(50);
    set_margin_start(50);
    set_margin_end(50);

    set_orientation(Gtk::ORIENTATION_VERTICAL);

    show_all_children();
    add(m_timeDropdown);
    add(m_calendar);
    add(m_reserveButton2);
    pack_start(m_successLabel);
    m_timeDropdown.set_no_show_all(true);
    m_timeDropdown.set_visible(false);

    m_calendar.set_no_show_all(true);
    m_calendar.hide();

    m_reserveButton2.set_no_show_all(true);
    m_reserveButton2.hide();
}

/**
 * Creates a dropdown box for every hour in the day
 */
void NapSpotBlock::initTimeDropdown() {
    m_timeDropdown.append("12:00 AM");
    m_timeDropdown.append("1:00 AM");
    m_timeDropdown.append("2:00 AM");
    m_timeDropdown.append("3:00 AM");
    m_timeDropdown.append("4:00 AM");
    m_timeDropdown.append("5:00 AM");
    m_timeDropdown.append("6:00 AM");
    m_timeDropdown.append("7:00 AM");
    m_timeDropdown.append("8:00 AM");
    m_timeDropdown.append("9:00 AM");
    m_timeDropdown.append("10:00 AM");
    m_timeDropdown.append("11:00 AM");
    m_timeDropdown.append("12:00 PM");
    m_timeDropdown.append("1:00 PM");
    m_timeDropdown.append("2:00 PM");
    m_timeDropdown.append("3:00 PM");
    m_timeDropdown.append("4:00 PM");
    m_timeDropdown.append("5:00 PM");
    m_timeDropdown.append("6:00 PM");
    m_timeDropdown.append("7:00 PM");
    m_timeDropdown.append("8:00 PM");
    m_timeDropdown.append("9:00 PM");
    m_timeDropdown.append("10:00 PM");
    m_timeDropdown.append("11:00 PM");
    m_timeDropdown.set_active(12);
}

/**
 * Displays the reservation methods when "Reserve" button is clicked
 */
void NapSpotBlock::reserveClicked() {
    m_reserveButton.set_visible(false);
    m_timeDropdown.set_visible(true);
    m_calendar.set_visible(true);
    m_reserveButton2.set_visible(true);
    m_reserveButton2.signal_clicked().connect(sigc::mem_fun(*this,&NapSpotBlock::reserveSpot));
}

/**
 * Creates a reservation
 */
void NapSpotBlock::reserveSpot() {
    m_timeDropdown.set_visible(false);
    m_calendar.set_visible(false);
    m_reserveButton.set_visible(true);
    m_reserveButton2.set_visible(false);

    guint month, day, year;
    m_calendar.get_date(year, month, day);

    std::string time = m_timeDropdown.get_active_text();
    std::string date = std::to_string(year) + "-" + std::to_string(month) + "-" + std::to_string(day) + ", " + time;

    int unixTime = getUnixTime(year,month,day,time);
    if (napspot->reserve_nap_spot(m_user_id,m_id,unixTime,date)) {
        m_successLabel.set_text("Your reservation has been made!");
    }
    else {
        m_successLabel.set_text("There was an issue creating your reservation. Please try again.");
    }
    m_reserveButton2.set_visible(false);
    m_reserveButton.set_visible(false);
}

/**
 * Gets the time
 * @param year year for reservation
 * @param month month of reservation
 * @param day day of reservation
 * @param t time
 * @return time as an integer
 */
int NapSpotBlock::getUnixTime(int year,int month,int day,std::string t) {
    int hour = getTime(std::move(t));
    hour -= 1;

    struct tm tm;
    time_t time;
    memset(&tm,0,sizeof(tm));

    std::string date = std::to_string(year) + "-" + std::to_string(month) + "-" + std::to_string(day) + " " + std::to_string(hour);

    strptime(date.c_str(),"%Y-%m-%d %H",&tm);
    time = mktime(&tm);

    return (int)time;
}

/**
 * Getter for the time in hours
 * @param time time to get
 * @return time as an hour integer
 */
int NapSpotBlock::getTime(const std::string& time) {
    std::string hourStr = time.substr(0,time.find(':'));
    int hour = stoi(hourStr);
    if (time.find("PM") != -1) {
        hour += 12;
    }
    return hour;
}

/**
 * Destructor for NapSpotBlock objects
 */
NapSpotBlock::~NapSpotBlock() {}