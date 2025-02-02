#include "DB_Clinic.hpp"

template <typename Tp>
using Uptr = std::unique_ptr<Tp>;

DB_Clinic::DB_Clinic(sql::Connection* conn):connection(conn){};


nlohmann::json DB_Clinic::getClinicInfo(sql::Connection* connection,const int clinic_id) {
    nlohmann::json clinicJson;
    try {
        Uptr<sql::PreparedStatement> pstmt(connection->prepareStatement(R"(
            SELECT name, address, phone FROM Clinic WHERE id = ?
        )"));
        pstmt->setInt(1, clinic_id);

        Uptr<sql::ResultSet> res(pstmt->executeQuery());
        if (res->next()) {
            clinicJson["clinicName"] = res->getString("name");
            clinicJson["clinicAddress"] = res->getString("address");
            clinicJson["clinicPhone"] = res->getString("phone");
        } else {
            clinicJson["clinicInfo"] = "Clinic not found.";
        }
    } catch (sql::SQLException& e) {
        std::cerr << "SQL Error in getClinicInfo: " << e.what() << std::endl;
    }

    return clinicJson;
}