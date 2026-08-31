create table users (
   user_id integer primary key,
   type varchar(255) not null,
   username varchar(255) not null,
   password varchar(255) not null,
   connection_id integer,
   foreign key (connection_id) references users(user_id)
);

create table nappingSpots (
   napSpot_id integer primary key,
   title varchar(255) not null,
   description text not null,
   uploader_id integer not null,
   avg_rating float not null,
   reserved int not null,
   photo text,
   quiet integer not null,
   noisy integer not null,
   allergy_friendly integer not null,
   dogs integer not null,
   cats integer not null,
   inside integer not null,
   outside integer not null,
   foreign key (uploader_id) references users(user_id)
);

create table reviews (
    review_id integer primary key,
    rating float not null,
    content text not null,
    user_id integer not null,
    napSpot_id integer not null,
    foreign key (user_id) references users(user_id),
    foreign key (napSpot_id) references nappingSpots(napSpot_id)
);

create table userHashtags (
   user_id integer not null,
   hashtag_id integer not null,
   foreign key (user_id) references users(user_id)
);

create table napSpotHashtags (
   napSpot_id integer not null,
   hashtag_id integer not null,
   foreign key (napSpot_id) references nappingSpots(napSpot_id)
);

create table reserve (
   reserve_id integer primary key,
   user_id integer not null,
   napSpot_id integer not null,
   reserve_date integer,
    str_date varchar(255) not null,
   foreign key (user_id) references users(user_id),
   foreign key (napSpot_id) references nappingSpots(napSpot_id)
);