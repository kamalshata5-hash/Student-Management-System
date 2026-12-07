#include <crow.h>
#include <sqlite3.h>

#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

class StudentDatabase {
private:
    sqlite3* db = nullptr;

public:
    explicit StudentDatabase(const std::string& filename) {
        std::filesystem::create_directories("data");

        if (sqlite3_open(filename.c_str(), &db) != SQLITE_OK) {
            std::string error = db ? sqlite3_errmsg(db) : "Could not open database";
            throw std::runtime_error(error);
        }

        const char* sql =
            "CREATE TABLE IF NOT EXISTS students ("
            "id INTEGER PRIMARY KEY, "
            "name TEXT NOT NULL, "
            "age INTEGER NOT NULL CHECK(age BETWEEN 1 AND 120));";

        char* message = nullptr;
        if (sqlite3_exec(db, sql, nullptr, nullptr, &message) != SQLITE_OK) {
            std::string error = message ? message : "Database setup failed";
            sqlite3_free(message);
            throw std::runtime_error(error);
        }
    }

    ~StudentDatabase() {
        if (db) sqlite3_close(db);
    }

    crow::json::wvalue getAll() {
        crow::json::wvalue::list students;
        const char* sql = "SELECT id, name, age FROM students ORDER BY id;";
        sqlite3_stmt* stmt = nullptr;

        if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK)
            throw std::runtime_error(sqlite3_errmsg(db));

        while (sqlite3_step(stmt) == SQLITE_ROW) {
            crow::json::wvalue student;
            student["id"] = sqlite3_column_int(stmt, 0);
            student["name"] = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
            student["age"] = sqlite3_column_int(stmt, 2);
            students.push_back(std::move(student));
        }

        sqlite3_finalize(stmt);
        return crow::json::wvalue(std::move(students));
    }

    bool add(int id, const std::string& name, int age, std::string& error) {
        const char* sql = "INSERT INTO students(id, name, age) VALUES(?, ?, ?);";
        sqlite3_stmt* stmt = nullptr;

        if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
            error = sqlite3_errmsg(db);
            return false;
        }

        sqlite3_bind_int(stmt, 1, id);
        sqlite3_bind_text(stmt, 2, name.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_int(stmt, 3, age);

        bool success = sqlite3_step(stmt) == SQLITE_DONE;
        if (!success) error = sqlite3_errmsg(db);
        sqlite3_finalize(stmt);
        return success;
    }

    bool remove(int id) {
        const char* sql = "DELETE FROM students WHERE id = ?;";
        sqlite3_stmt* stmt = nullptr;

        if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK)
            return false;

        sqlite3_bind_int(stmt, 1, id);
        bool success = sqlite3_step(stmt) == SQLITE_DONE &&
                       sqlite3_changes(db) > 0;
        sqlite3_finalize(stmt);
        return success;
    }
};

std::string readFile(const std::string& path) {
    std::ifstream file(path, std::ios::binary);
    if (!file) return "";
    std::ostringstream content;
    content << file.rdbuf();
    return content.str();
}

crow::response jsonResponse(int status, const crow::json::wvalue& body) {
    crow::response response(status, body.dump());
    response.set_header("Content-Type", "application/json; charset=utf-8");
    return response;
}

int main() {
    try {
        StudentDatabase database("data/students.db");
        crow::SimpleApp app;

        CROW_ROUTE(app, "/")([] {
            auto page = readFile("public/index.html");
            return page.empty() ? crow::response(404, "index.html not found")
                                : crow::response(200, page);
        });

        CROW_ROUTE(app, "/styles.css")([] {
            auto css = readFile("public/styles.css");
            crow::response response(200, css);
            response.set_header("Content-Type", "text/css");
            return response;
        });

        CROW_ROUTE(app, "/app.js")([] {
            auto js = readFile("public/app.js");
            crow::response response(200, js);
            response.set_header("Content-Type", "application/javascript");
            return response;
        });

        CROW_ROUTE(app, "/api/students").methods(crow::HTTPMethod::GET)
        ([&database] {
            try {
                return jsonResponse(200, database.getAll());
            } catch (const std::exception& e) {
                crow::json::wvalue error;
                error["error"] = e.what();
                return jsonResponse(500, error);
            }
        });

        CROW_ROUTE(app, "/api/students").methods(crow::HTTPMethod::POST)
        ([&database](const crow::request& request) {
            auto body = crow::json::load(request.body);
            if (!body || !body.has("id") || !body.has("name") || !body.has("age")) {
                crow::json::wvalue error;
                error["error"] = "Please provide ID, name and age.";
                return jsonResponse(400, error);
            }

            int id = body["id"].i();
            int age = body["age"].i();
            std::string name = body["name"].s();

            if (id <= 0 || name.empty() || age < 1 || age > 120) {
                crow::json::wvalue error;
                error["error"] = "Enter a positive ID, a name, and an age from 1 to 120.";
                return jsonResponse(400, error);
            }

            std::string errorMessage;
            if (!database.add(id, name, age, errorMessage)) {
                crow::json::wvalue error;
                error["error"] = errorMessage.find("UNIQUE") != std::string::npos
                    ? "This student ID already exists."
                    : "Could not add student: " + errorMessage;
                return jsonResponse(409, error);
            }

            crow::json::wvalue result;
            result["message"] = "Student added successfully.";
            return jsonResponse(201, result);
        });

        CROW_ROUTE(app, "/api/students/<int>").methods(crow::HTTPMethod::DELETE)
        ([&database](int id) {
            if (!database.remove(id)) {
                crow::json::wvalue error;
                error["error"] = "Student not found.";
                return jsonResponse(404, error);
            }
            crow::json::wvalue result;
            result["message"] = "Student deleted successfully.";
            return jsonResponse(200, result);
        });

        std::cout << "Student Management System is running at "
                  << "http://localhost:18080\n";
        app.port(18080).multithreaded().run();
    } catch (const std::exception& e) {
        std::cerr << "Startup error: " << e.what() << '\n';
        return 1;
    }
    return 0;
}
