#pragma once
// =====================================================
//   Rose SmartControlSys — ملف الإعدادات
//   ده الملف الوحيد اللي محتاج تعدّل فيه.
// =====================================================
//  قواعد بسيطة:
//  - غيّر اللي بين علامتين التنصيص "..." أو الرقم بس.
//  - متمسحش علامة ; اللي في آخر كل سطر.
//  - السطور اللي عليها [موقع] تقدر تغيّرها بعدين من الموقع،
//    والقيمة اللي هنا هي اللي بتشتغل في أول تشغيل.
// =====================================================


// ---------- 1) الاسم ----------
const char* CFG_DEVICE_NAME = "Smart Control";   // [موقع] اسم شبكة الطوارئ واسم الصفحة (لحد 24 حرف)
const char* CFG_HOST_NAME   = "smartcontrol";    // [موقع] الموقع هيبقى http://smartcontrol.local (حروف إنجليزي صغيرة وأرقام و - بس)


// ---------- 2) الباسوردات ----------
const char* CFG_AP_PASS     = "12345678";   // [موقع] باسورد شبكة الطوارئ (8 حروف على الأقل)
const char* CFG_ADMIN_USER  = "admin";      // [موقع] اسم الدخول لصفحات الإعدادات
const char* CFG_ADMIN_PASS  = "admin1234";  // [موقع] باسورد صفحات الإعدادات


// ---------- 3) جوجل (Sinric Pro) ----------
// سيبتها فاضية عن قصد. حط مفاتيحك هنا، أو دخلها من صفحة /google
const char* CFG_SINRIC_KEY    = "";   // [موقع] App Key
const char* CFG_SINRIC_SECRET = "";   // [موقع] App Secret
const char* CFG_LOCK_ID       = "";   // [موقع] Device ID بتاع القفل (لو فيه سيرفو)


// ---------- 4) الريلايات (أول تشغيل بس) ----------
// بعد أول تشغيل، الريلايات بتتعدل من صفحة /hardware
// البِنات المسموحة: 2 4 12 13 14 15 16 17 19 21 22 25 26 27 32 33
struct DefaultRelay { const char* name; int pin; const char* sinricId; };  // متلمسش السطر ده
const DefaultRelay CFG_RELAYS[] = {
  // الاسم          GPIO   Google Device ID (أو "" لو مش على جوجل)
  { "Relay 1",      26,    "" },
  { "Relay 2",      27,    "" },
  { "Relay 3",      32,    "" },
  { "Relay 4",      33,    "" },
  { "Relay 5",      25,    "" },
  { "Relay 6",      13,    "" },
};


// ---------- 5) زرار الـ ESP (أول تشغيل بس) ----------
// بعد أول تشغيل، الزراير بتتعدل من صفحة /hardware
const int  CFG_BUTTON_PIN      = 17;    // -1 = مفيش زرار
const int  CFG_BUTTON_TARGET   = 0;     // رقم الريلاي من الجدول اللي فوق (0 = أول واحد)، أو -1 = القفل
const bool CFG_BUTTON_LATCHING = true;  // true = مفتاح حيطة ثابت، false = زرار ضاغط


// ---------- 6) السيرفو (القفل) ----------
const bool  CFG_SERVO_ENABLED    = true;      // [موقع] خليها false لو مفيش سيرفو
const char* CFG_LOCK_NAME        = "Lock";    // [موقع] الاسم اللي بيظهر في الموقع
const int   CFG_SERVO_PIN        = 18;
const int   CFG_SERVO_LOCK_ANGLE = 0;         // زاوية القفل
const int   CFG_SERVO_OPEN_ANGLE = 120;       // زاوية الفتح
const int   CFG_SERVO_MIN_US     = 500;
const int   CFG_SERVO_MAX_US     = 2400;


// ---------- 7) البازر ----------
const int  CFG_BUZZER_PIN        = 23;
const bool CFG_BUZZER_IS_ACTIVE  = true;   // true = بازر active (بيزن لوحده)، false = passive
const bool CFG_BUZZER_ACTIVE_LOW = false;  // true لو البازر بيشتغل على LOW
const unsigned long CFG_BUZZ_MS  = 300;    // مدة الزنة بالمللي ثانية


// ---------- 8) مستقبل الـ IR ----------
const int CFG_IR_PIN = 5;