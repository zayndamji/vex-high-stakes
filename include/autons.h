#include "barc/intake.hpp"

enum AutonType { NEGATIVE, POSITIVE, AWP };
enum MatchType { QUALS, ELIMS, SKILLS };
enum RiskLevel { SAFE, RUSH };

extern const barc::AllianceColor color;
extern const AutonType autonType;
extern const MatchType matchType;
extern const RiskLevel riskLevel;
extern const bool withAllianceStake;

void skills();
void negative_rush();
void positive_rush();
void negative_safe();
void positive_safe();