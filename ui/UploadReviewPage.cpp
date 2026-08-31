/**
 * The Upload Review Page class allows users to write reviews about their napping experience
 *
 * @author Imaan Ali
 * @author Jasmina Frederico
 */

#include "UploadReviewPage.h"
#include <iostream>
#include "backend/Review.h"

/**
 * Constructor for UploadReviewPage objects
 */
UploadReviewPage::UploadReviewPage() {
    set_orientation(Gtk::ORIENTATION_VERTICAL);

    m_UploadLabel.set_text("Upload a Review");
    m_ReviewInput.set_placeholder_text("Enter your review here:");
    m_UploadButton.set_label("Upload");
    m_UploadButton.signal_clicked().connect(sigc::mem_fun(*this,&UploadReviewPage::modelUploadReview));

    pack_start(m_UploadLabel);
    pack_start(m_ReviewInput);
    pack_start(m_UploadButton);
}

/**
 * UNUSED METHOD
 *
 * would call on the model class to upload the review
 */
void UploadReviewPage::modelUploadReview() {
}


/**
 * Destructor for UploadReviewPage objects
 */
UploadReviewPage::~UploadReviewPage() {

}