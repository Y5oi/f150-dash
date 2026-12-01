// F-150 aux-light flasher — ESP32 drives dedicated LED pods/bar, NO factory wiring touched.
// Four channels (one per corner) switch the LOW side (ground) of each aux light through a
// MOSFET module. Patterns: wig-wag, police cross, side-to-side, flash, strobe, chase.
// A button cycles patterns; an arm switch must be closed (to GND) or everything stays dark.
//
// Safety model: this box only ever powers EXTRA lights you added. It cannot affect the truck's
// own lights, because it isn't wired to them. Still: mount the arm switch where only you reach it,
// and feed 12V from an IGNITION-SWITCHED source so it can't run with the key out.

const uint8_t CH[4] = {13, 12, 14, 27};   // FL, FR, RL, RR  -> MOSFET module inputs
enum { FL = 1 << 0, FR = 1 << 1, RL = 1 << 2, RR = 1 << 3, ALL = 0x0F };
const uint8_t LEFT = FL | RL, RIGHT = FR | RR, DIAG_A = FL | RR, DIAG_B = FR | RL;

const uint8_t PIN_BTN = 33;   // momentary button to GND: short press = next pattern, hold = off
const uint8_t PIN_ARM = 32;   // arm switch to GND (closed = armed). Open = all lights off.
const bool ACTIVE_LOW = false; // set true if your MOSFET/relay module turns ON with a LOW input

struct Step { uint8_t mask; uint16_t ms; };

// Each pattern is a list of steps (which corners are lit, for how long) that loops.
const Step P_WIGWAG[]  = {{LEFT,150},{RIGHT,150}};
const Step P_POLICE[]  = {{DIAG_A,60},{0,45},{DIAG_A,60},{0,45},{DIAG_A,60},{0,120},
                          {DIAG_B,60},{0,45},{DIAG_B,60},{0,45},{DIAG_B,60},{0,120}};
const Step P_SIDE[]    = {{LEFT,90},{0,70},{LEFT,90},{0,160},{RIGHT,90},{0,70},{RIGHT,90},{0,160}};
const Step P_FLASH[]   = {{ALL,110},{0,110}};
const Step P_STROBE[]  = {{ALL,45},{0,45},{ALL,45},{0,260}};
const Step P_CHASE[]   = {{FL,110},{FR,110},{RR,110},{RL,110}};

struct Pattern { const Step* steps; uint8_t len; };
#define PAT(a) {a, sizeof(a)/sizeof(a[0])}
const Pattern PATTERNS[] = { PAT(P_WIGWAG), PAT(P_POLICE), PAT(P_SIDE), PAT(P_FLASH), PAT(P_STROBE), PAT(P_CHASE) };
const uint8_t N_PAT = sizeof(PATTERNS)/sizeof(PATTERNS[0]);

int pattern = -1;            // -1 = off
uint8_t step = 0;
uint32_t stepStart = 0;

void writeMask(uint8_t mask) {
  for (uint8_t i = 0; i < 4; i++) {
    bool on = mask & (1 << i);
    digitalWrite(CH[i], on ^ ACTIVE_LOW ? HIGH : LOW);
  }
}

void setup() {
  for (uint8_t i = 0; i < 4; i++) pinMode(CH[i], OUTPUT);
  pinMode(PIN_BTN, INPUT_PULLUP);
  pinMode(PIN_ARM, INPUT_PULLUP);
  writeMask(0);
}

// Debounced button: returns 1 on a short press, 2 on a hold (>600 ms), 0 otherwise.
uint8_t readButton() {
  static bool was = false; static uint32_t downAt = 0; static bool held = false;
  bool now = digitalRead(PIN_BTN) == LOW;
  uint8_t ev = 0;
  if (now && !was) { downAt = millis(); held = false; }
  if (now && !held && millis() - downAt > 600) { held = true; ev = 2; }
  if (!now && was && !held && millis() - downAt > 30) ev = 1;
  was = now;
  return ev;
}

void loop() {
  if (digitalRead(PIN_ARM) != LOW) {       // not armed -> force everything off
    if (pattern != -1) { pattern = -1; writeMask(0); }
    readButton();                          // keep button state fresh
    return;
  }

  uint8_t ev = readButton();
  if (ev == 2) { pattern = -1; writeMask(0); }               // hold = all off
  else if (ev == 1) {                                        // short press = next pattern
    pattern = (pattern + 2) % (N_PAT + 1) - 1;               // cycle -1,0,1,..,N_PAT-1
    step = 0; stepStart = millis();
    writeMask(pattern < 0 ? 0 : PATTERNS[pattern].steps[0].mask);
  }

  if (pattern < 0) return;
  const Pattern& p = PATTERNS[pattern];
  if (millis() - stepStart >= p.steps[step].ms) {            // this step's time is up -> next
    step = (step + 1) % p.len;
    stepStart = millis();
    writeMask(p.steps[step].mask);
  }
}
