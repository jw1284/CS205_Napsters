#include <iostream>
#include "gtest/gtest.h"
#include "backend/nappingspot.h"
#include "backend/Account.h"
#include "backend/Model.h"
#include "backend/Review.h"
#include "backend/Reservation.h"


// The fixture for testing class Account.
class AccountTest : public ::testing::Test {
protected:
    Account *acc{};
    AccountTest() {// You can do set-up work for each test here.
        acc = new Account();
    }
    virtual ~AccountTest() {// You can do clean-up work that doesn’t throw exceptions here.
        delete acc;
    }
// Objects declared here can be used by all tests in the test case.
    std::string u1 = "test";
    std::string u2 = "tested";
    std::string u3 = "tester";
    std::string u4 = "newPet";
};
TEST_F(AccountTest, validUser) {
/** test the fixture strings **/
    ASSERT_TRUE(acc->checkValidUser(u1))<<"should be true";
    ASSERT_FALSE(acc->checkValidUser("abcd"))<<" should be false!";
}
TEST_F(AccountTest, login) {
/** test the fixture strings **/
    ASSERT_TRUE(acc->login(u1,"test")) << "should be true!";
    ASSERT_FALSE(acc->login(u1,"no"))<< "should be false!";
}
TEST_F(AccountTest, getID){
    ASSERT_EQ(acc->getID(u1),1);
    ASSERT_EQ(acc->getID(u2),2);
    ASSERT_EQ(acc->getID(u3),3);
}
//TEST_F(AccountTest, transfer) {//disconnect three from two, reconnect two with one ONLY WORKS ONCE
//    ASSERT_TRUE(acc->transfer(u2, u3, u1)) << "should return true";
//}
//TEST_F(AccountTest, connect){
//    ASSERT_TRUE(acc->connection(u3,u2))<<"should return true";
//}
TEST_F(AccountTest, retrieve){
    ASSERT_EQ(acc->retrieveConnection(u2),u3);
}
TEST_F(AccountTest, show){
    ASSERT_EQ(acc->showData(u3),"3 petOwner tester tester 2") <<"should be true!";
}
TEST_F(AccountTest, create){
    acc->create_account("petOwner", u4, u4);
    ASSERT_EQ(acc->getID(u4),4);
    ASSERT_TRUE(acc->checkValidUser(u4))<<"should be true";
}
TEST_F(AccountTest, avail){
    ASSERT_TRUE(acc->check_avail_username("something"));
    ASSERT_FALSE(acc->check_avail_username(u1));
}
//// The fixture for testing class Model, cannot start because i do not know what the methods do
class ModelTest : public ::testing::Test {
protected:
    Model* m{};
    ModelTest() {
    m = new Model();
    }
    virtual ~ModelTest() {
    delete m;
    }
};
TEST_F(ModelTest, loggedIn){
    ASSERT_TRUE(m->login("test", "test"));
}

// The fixture for testing class NappingSpot.
class NappingSpotTest : public ::testing::Test {
protected:

    NappingSpotTest() {
    }
    virtual ~NappingSpotTest() {
    }
    virtual void SetUp() {

        ns1 = new NappingSpot(1);
        ns2 = new NappingSpot(2);
    }
    virtual void TearDown() {
        delete ns1;
        delete ns2;
    }

    NappingSpot *ns1;
    NappingSpot *ns2;
};
TEST_F(NappingSpotTest, getID){
    ASSERT_EQ(ns1->getID(),1);
    ASSERT_EQ(ns2->getID(),2);
}
TEST_F(NappingSpotTest, getNum){
    ASSERT_EQ(ns1->getNumSpots(),1);
}
TEST_F(NappingSpotTest, reserve){
    ASSERT_TRUE(ns2->reserve_nap_spot(3, 2, 1711771200,"2024-3-29, 12:00 PM"));
}

class ReservationTest : public ::testing::Test {
protected:
    Reservation *res{};
    ReservationTest() {
        res = new Reservation(2,1,1,"quaint spot",1711771200, "2024-3-29, 12:00 PM");
    }
    virtual ~ReservationTest() {
        delete res;
    }
};
TEST_F(ReservationTest, getStrDate){
    ASSERT_EQ(res->getStrDate(),"2024-3-29, 12:00 PM");
}
TEST_F(ReservationTest, getNS){
    ASSERT_EQ(res->getNapSpotID(),1);
}
TEST_F(ReservationTest, getTitle){
    ASSERT_EQ(res->getTitle(),"quaint spot");
}
TEST_F(ReservationTest, getUsrID){
    ASSERT_EQ(res->getUserID(),1);
}

class ReviewTest : public ::testing::Test {
protected:
    Review *rev{};
    ReviewTest() {
        rev = new Review();
    }
    virtual ~ReviewTest() {
        delete rev;
    }
};
TEST_F(ReviewTest, create){
    ASSERT_TRUE(rev->create_review(4,"quaint spot",2,5 ));
}

//main function to run all tests
int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}