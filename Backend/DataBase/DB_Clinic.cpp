#include "DB_Clinic.hpp"

template <typename Tp>
using Uptr = std::unique_ptr<Tp>;

DB_Clinic::DB_Clinic(sql::Connection* conn):connection(conn){};


nlohmann::json DB_Clinic::getClinicInfo(const int clinic_id) {
    nlohmann::json clinicJson;
    try {
        Uptr<sql::PreparedStatement> pstmt(connection->prepareStatement(R"(
            SELECT name, address, phone FROM clinic WHERE id = ?
        )"));
        pstmt->setInt(1, clinic_id);

        Uptr<sql::ResultSet> res(pstmt->executeQuery());
        if (res->next()) {
            clinicJson["name"] = res->getString("name");
            clinicJson["address"] = res->getString("address");
            clinicJson["phone"] = res->getString("phone");
        } else {
            clinicJson["clinicInfo"] = "Clinic not found.";
        }
    } catch (sql::SQLException& e) {
        std::cerr << "SQL Error in getClinicInfo: " << e.what() << std::endl;
    }

    return clinicJson;
}