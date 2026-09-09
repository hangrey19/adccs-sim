#pragma once
#include "CoordinateConverter.h"
#include <cmath>

enum class ThreatLevel { LOW, MEDIUM, HIGH };

struct ThreatAssessment {
    ThreatLevel level;
    float distanceToOrigin_m;
    float closingSpeed_ms;      // duong = dang tien lai gan tram quan sat (0,0,0)
    float timeToClosestApproach_s;  // uoc tinh thoi gian den diem gan nhat (neu am = da qua)
};

// ThreatScorer - danh gia muc do uu tien cua 1 track dua tren vi tri + van toc
// (lay tu Kalman Filter). Logic THUAN TUY dua tren hinh hoc/dong hoc (khoang
// cach, toc do tiep can) - giong bai toan tranh va cham trong ATC/robotics,
// khong lien quan gi den dan duong vu khi hay he thong sat thuong.
class ThreatScorer {
public:
    // Nguong cau hinh duoc (co the doc tu ConfigManager sau nay neu can, hien
    // tai hardcode hop ly cho pham vi demo cua project).
    ThreatScorer(float highDistanceThreshold_m = 3000.0f,
                 float mediumDistanceThreshold_m = 8000.0f)
        : highDistThreshold_(highDistanceThreshold_m),
          mediumDistThreshold_(mediumDistanceThreshold_m) {}

    ThreatAssessment assess(const CartesianPos& pos, const CartesianPos& vel) const {
        float distance = std::sqrt(pos.x * pos.x + pos.y * pos.y + pos.z * pos.z);

        // Closing speed = thanh phan van toc HUONG VE tram quan sat (0,0,0).
        // Tich vo huong cua vector van toc voi vector "huong ve goc toa do"
        // (chinh la -pos, chuan hoa). Am = dang ra xa, duong = dang tien lai.
        float closingSpeed = 0.0f;
        if (distance > 1e-3f) {
            float dirX = -pos.x / distance;
            float dirY = -pos.y / distance;
            float dirZ = -pos.z / distance;
            closingSpeed = vel.x * dirX + vel.y * dirY + vel.z * dirZ;
        }

        // Time-To-Closest-Approach: neu dang tien lai (closingSpeed > 0),
        // uoc tinh don gian = khoang cach / toc do tiep can. Neu dang ra xa
        // hoac dung yen, coi nhu "khong bao gio den gan hon" (tra ve -1).
        float ttca = (closingSpeed > 0.1f) ? (distance / closingSpeed) : -1.0f;

        ThreatLevel level = ThreatLevel::LOW;
        if (closingSpeed > 0.0f) {
            if (distance < highDistThreshold_) {
                level = ThreatLevel::HIGH;
            } else if (distance < mediumDistThreshold_) {
                level = ThreatLevel::MEDIUM;
            }
        }
        // Muc tieu dang ra xa (closingSpeed <= 0) luon duoc coi LOW bat ke
        // khoang cach - khong con la moi uu tien theo dinh nghia bai toan nay.

        return ThreatAssessment{level, distance, closingSpeed, ttca};
    }

    static const char* levelToString(ThreatLevel level) {
        switch (level) {
            case ThreatLevel::LOW:    return "LOW";
            case ThreatLevel::MEDIUM: return "MEDIUM";
            case ThreatLevel::HIGH:   return "HIGH";
        }
        return "?";
    }

private:
    float highDistThreshold_;
    float mediumDistThreshold_;
};
