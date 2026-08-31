opendbms:
	sqlite3 ./napsters.sqlite

drop:
	sqlite3 ./napsters.sqlite < sql/drop_tables.sql

build:
	sqlite3 ./napsters.sqlite < sql/build_tables.sql

clean:
	rm -f napsters.sqlite
