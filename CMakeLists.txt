cmake_minimum_required(VERSION 3.22)
project(jade)

set(CMAKE_CXX_STANDARD 14)

include_directories(.)

include_directories(googletest googletest/include googletest/include/gtest)
add_executable(unittests googletest/src/gtest-all.cc
        test/unittest.cpp backend/nappingspot.h backend/Account.h backend/Model.h backend/Account.cpp backend/Model.cpp backend/nappingspot.cpp
        backend/Review.h backend/Review.cpp backend/Reservation.h backend/Reservation.cpp
        dbtools/table.cpp
        dbtools/table.h
        dbtools/database.cpp
        dbtools/database.h)

find_package(PkgConfig)
pkg_check_modules(GTKMM gtkmm-3.0)
include_directories(${GTKMM_INCLUDE_DIRS})
link_directories(${GTKMM_LIBRARY_DIRS})

add_executable(jade
        main.cpp
        dbtools/table.cpp
        dbtools/table.h
        dbtools/database.cpp
        dbtools/database.h
        backend/nappingspot.cpp
        backend/nappingspot.h
        ui/HomePage.cpp
        ui/HomePage.h
        backend/Account.cpp
        backend/Account.h
        backend/Model.cpp
        backend/Model.h
        backend/Model.h
        ui/UploadReviewPage.cpp
        ui/UploadReviewPage.h
        ui/NapSpotBlock.cpp
        ui/NapSpotBlock.h
        backend/Review.cpp
        backend/Review.h
        ui/MainApplication.cpp
        ui/MainApplication.h
        ui/ReservationBlock.cpp
        ui/ReservationBlock.h
        backend/Reservation.cpp
        backend/Reservation.h
)

include_directories(/usr/include)
link_directories(/usr/lib)
target_link_libraries(jade sqlite3)
target_link_libraries(unittests sqlite3)


target_link_libraries(jade ${GTKMM_LIBRARIES})
