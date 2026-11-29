# FORScan PIDs on this truck (2017 F-150 5.0, FORScan 2.3.71)

Readings FORScan offers per module that matter for the dash. Names are FORScan's; the raw request codes (Ford mode 22 DIDs)
still have to be matched with the dash's Scanner page or a FORScan log of each module.

## PCM – engine computer
| Name | What it is | Dash use |
|---|---|---|
| BOO1 / BOO2 | Brake pedal position / brake pressure applied | real brake light |
| TR | Transmission range (P R N D) | show PRNDL |
| TFT | Transmission fluid temperature | trans temp (confirm formula) |
| TCC_RAT, TRAN_RAT, GEAR_RAT | Converter slip ratio, measured and commanded gear ratio | exact gear and shift timing live |
| EOP_PRESS, OIL_LOW_SW | Engine oil pressure, low oil pressure switch | oil pressure gauge |
| OIL_REMAIN | Engine oil life remaining | service reminder |
| KNOCK_1, KNOCK_2, KNOCK_SPRK | Knock sensors, knock spark retard | tuning safety |
| SPARKADV | Spark advance | timing (also standard PID 0E) |
| MISFIRE, NUM_MISFIRE | Misfire detected now, misfires last cycle | warning |
| CHT | Cylinder head temperature | engine temp |
| CATEMP11 / CATEMP21 | Catalyst temperature banks 1/2 | pops-and-crackles safety |
| R_DIFF_TEMP | Rear differential fluid temperature | towing / heat |
| AAT, IAT | Outside air, intake air | temps page |
| LFC / HFC (control) | Cooling fan low / high | parked-only controls |
| GRILL_* | Grille shutter | status |

## ABS – brakes and stability
| Name | What it is | Dash use |
|---|---|---|
| LAT_ACCL, LNGACC / LONG_ACCL | Lateral and longitudinal accelerometers | g-force, pitch/roll when stopped |
| YAW_RATE, ROLL_RATE | Yaw rate, roll rate | motion page |
| STR_ANG_ABS | Steering wheel angle | steering display |
| LF_WSPD, RF_WSPD, LR_WSPD, RR_WSPD | Wheel speeds | wheel slip |
| BRKHYDPRESS, BRAKE_SW, BOO_ABS | Brake pressure, brake switch | brake light and how hard |
| R_GEAR_SW, VSS, VPWR_ABS | Reverse switch, speed, module voltage | |

## BdyCM – body module
| Name | What it is | Dash use |
|---|---|---|
| TPM_PRES_LF / _RF / _LRO / _RRO | Tire pressures | tires page |
| TPM_HITS_*, TPM_MSG_*, TPM_S_ID_* | Sensor hit rate, message count, sensor IDs | find the missing sensor |
| TPMS_STATUS, TPM_WRN_L | TPMS status, warning light | |
| BAT_ST_CHRG, BAT_CURRENT, BAT_TEMP, BATTERY_AGE | Battery state of charge, current, temperature, age | power page |
| BOO_1 / BOO_2, BRAKE_LMP | Brake switches, brake lamp switch | |
| AJR_* | Door, hood, tailgate ajar | door status |
| Control: LOW_BEAM_LT/RT, HI_BEAM_LT/RT, FOG_LAMP_LF/RF, TRN_LMP_LF/RF/LR/RR, PARK_LAMPS_F/R, POS_LAMP_LF/RF, STOP_LMP_LT/RT/CHM, RVRS_LMPS, HORN_RELAY | Individual lights and horn | parked-only controls (needs a FORScan-recommended adapter) |

## PSCM – power steering
SW_ANGLE (steering wheel angle), SWRS (steering rotation speed), SSHFT_TQ_S2 (steering torque), EPAS_MOTOR current.

## IPC – instrument cluster
OIL_PRESS, ODOMETER, FUELLEVEL (the smoothed gauge value), TRANS_TEMP (gauge pointer), indicator lamps LMP_DIR_L/R,
LMP_HI_BM, LMP_MIL, LMP_TPMS_A, LMP_PRK_BRK, ENG_TIME_T / ENGIDL_TIM (engine and idle hours).

## RCM – airbags
Seatbelt status and airbag circuits only: nothing for the dash.

## ABS codes found by the dash Scanner (second network, cable switch on MS)
Module request 0x760 / reply 0x768. From `logs/scan_ABS_202611272204.csv` lined up with `logs/ABS_log.csv`.

| DID | Bytes | Meaning | Confidence |
|---|---|---|---|
| 2B00 | 4, byte 0 bit 7 | Brake pedal on (BOO_ABS) | confirmed: on exactly during both brake presses |
| 2B0D | 2, unsigned | Brake line pressure, ≈ 35 kPa per count (235 ≈ 8,230 kPa) | strong: peak matches FORScan's 8,232 kPa |
| 2B0C | 2, signed | Lateral acceleration, 0.01 g per count (−6 = −0.06 g parked) | strong: matches FORScan LAT_ACCL at rest |
| 2800 | 2, signed | Longitudinal acceleration, 0.01 g per count | likely |
| 2825 | 2, signed | Slow drift (−680 → −757), not steering: did not follow full lock in `scan_ABS_202611272210.csv` | ruled out as steering |
| 2862, 2B12, 2B0B, 2B2C | | Noisy or bit-field values (vertical accel / status) | unknown |

## BdyCM output control test (vLinker FS USB, 2026-11-29, parked, ignition on)
FORScan Live data → BdyCM → Type Control → Control window. Closing the window hands control back to the module.

| Control | Result on this truck |
|---|---|
| LOW_BEAM_LT / LOW_BEAM_RT (Active) | works, each side on its own |
| HI_BEAM_LT (Active) | works, left only (right assumed same) |
| PARK_LAMPS_F | works: amber stripe in both headlamps |
| POS_LAMP_LF | no visible light |
| FOG_LAMP_LF/RF | truck has no fog lamps |
| RVRS_LMPS | works, both reverse lamps |
| STOP_LMP_CHM | no response |
| STOP_LMP_LT | no response |
| TRN_LMP_LR, TRN_LMP_LF, TRN_LMP_RF | work, each corner on its own (RR assumed same) |
| HORN_RELAY (HONK then OFF) | works |
| Not tested | PARK_LAMPS_R, STOP_LMP_RT, TRN_LMP_RR, HI_BEAM_RT |

Raw UDS commands still to be captured before the dash can send them.
