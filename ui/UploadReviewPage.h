//
// Created by Imaan Ali on 4/12/24.
//

#ifndef JADE_UPLOADREVIEWPAGE_H
#define JADE_UPLOADREVIEWPAGE_H
#include <gtkmm.h>

/**
 * @class UploadReviewPage
 * @brief a page for uploading a review
 */
class UploadReviewPage : public Gtk::Box {
    /**
     * @brief constructor
     */
public:
    UploadReviewPage();
    /**
     * deconstructor
     */
    virtual ~UploadReviewPage();

    /**
     * @brief handles the upload review process
     */
    void modelUploadReview();

protected:
    Gtk::Label m_UploadLabel;
    Gtk::Entry m_ReviewInput;
    Gtk::Button m_UploadButton;
};

#endif //JADE_UPLOADREVIEWPAGE_H
