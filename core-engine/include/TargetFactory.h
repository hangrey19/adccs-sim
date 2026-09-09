#pragma once

enum class TargetProfile { SMALL, MEDIUM, LARGE };

// TargetFactory - Factory Pattern don gian: tach logic "phan loai muc tieu"
// ra khoi noi su dung (TrackManager)
class TargetFactory {
public:
    static TargetProfile classifyByRcs(float rcs_m2) {
        if (rcs_m2 < 2.0f) {
            return TargetProfile::SMALL;
        } else if (rcs_m2 < 10.0f) {
            return TargetProfile::MEDIUM;
        }
        return TargetProfile::LARGE;
    }

    static const char* profileToString(TargetProfile profile) {
        switch (profile) {
            case TargetProfile::SMALL:  return "SMALL";
            case TargetProfile::MEDIUM: return "MEDIUM";
            case TargetProfile::LARGE:  return "LARGE";
        }
        return "?";
    }
};
