/************************************************************************
 *                                                                      *
 *  This source code needs to be compiled for the board                 *
 *  NodeMCU 1.0 (ESP-12E Module)                                        *
 *                                                                      *
 ************************************************************************
 *                                                                      *
 *    airRohr firmware                                                  *
 *    Copyright (C) 2016-2021  Code for Stuttgart a.o.                  *
 *    Copyright (C) 2021-2024  Sensor.Community a.o.                    *
 *    Copyright (C) 2019-2020  Dirk Mueller                             *
 *                                                                      *
 * This program is free software: you can redistribute it and/or modify *
 * it under the terms of the GNU General Public License as published by *
 * the Free Software Foundation, either version 3 of the License, or    *
 * (at your option) any later version.                                  *
 *                                                                      *
 * This program is distributed in the hope that it will be useful,      *
 * but WITHOUT ANY WARRANTY; without even the implied warranty of       *
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the        *
 * GNU General Public License for more details.                         *
 *                                                                      *
 * You should have received a copy of the GNU General Public License    *
 * along with this program. If not, see <http://www.gnu.org/licenses/>. *
 *                                                                      *
 ************************************************************************
 * OK LAB Particulate Matter Sensor                                     *
 *      - nodemcu-LoLin board                                           *
 *      - Nova SDS0111                                                  *
 *  http://inovafitness.com/en/Laser-PM2-5-Sensor-SDS011-35.html        *
 *                                                                      *
 * Wiring Instruction see included Readme.md                            *
 *                                                                      *
 ************************************************************************
 *                                                                      *
 * Alternative                                                          *
 *      - nodemcu-LoLin board                                           *
 *                                                                      *
 * Wiring Instruction:                                                  *
 *      Pin 2 of dust sensor PM2.5 -> Digital 6 (PWM)                   *
 *      Pin 3 of dust sensor       -> +5V                               *
 *      Pin 4 of dust sensor PM1   -> Digital 3 (PMW)                   *
 *                                                                      *
 *                                                                      *
 ************************************************************************
 *                                                                      *
 * Please check Readme.md for other sensors and hardware                *
 *                                                                      *
 ************************************************************************
 *
 * latest build
 * RAM:   [====      ]  41.8% (used 34220 bytes from 81920 bytes)
 * Flash: [=======   ]  67.1% (used 701191 bytes from 1044464 bytes)
 *
 ************************************************************************/
 
#define WEBSERVER_MAX_POST_ARGS 50

#include <WString.h>
#include <pgmspace.h>

// increment on change
// Fork Zisternenbetrieb auf Basis von NRZ-2024-135: Datum des Releases, bei jedem
// neuen Release anpassen. Das "N" am Anfang muss bleiben - readConfig() erkennt
// daran eine von dieser Firmware geschriebene config.json.
#define SOFTWARE_VERSION_STR "NRZ-2026-12-29-zisterne"
String SOFTWARE_VERSION(SOFTWARE_VERSION_STR);

/*****************************************************************
 * Includes                                                      *
 *****************************************************************/

#if defined(ESP8266)
#include <FS.h> // must be first
#include <ESP8266HTTPClient.h>
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <ESP8266mDNS.h>
#include <SoftwareSerial.h>
#include <Hash.h>
#include <ctime>
#include <coredecls.h>
#include <sntp.h>
#endif

#if defined(ESP32)
#define FORMAT_SPIFFS_IF_FAILED true
#include <FS.h>
#include <HTTPClient.h>
#include <SPIFFS.h>
#include <WiFi.h>
#include <WiFiClient.h>
#include <WiFiClientSecure.h>
#include <HardwareSerial.h>
#include <hwcrypto/sha.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#endif

#include <ArduinoOTA.h>

// includes common to ESP8266 and ESP32 (especially external libraries)
#include "./oledfont.h" // avoids including the default Arial font, needs to be included before SSD1306.h
#include <SSD1306.h>
#include <SH1106.h>
#include <LiquidCrystal_I2C.h>
#define ARDUINOJSON_ENABLE_ARDUINO_STREAM 0
#define ARDUINOJSON_ENABLE_ARDUINO_PRINT 0
#define ARDUINOJSON_DECODE_UNICODE 0
#include <ArduinoJson.h>
#include <vector>
#include <DNSServer.h>
#include "./DHT.h"
#include <Adafruit_HTU21DF.h>
#include <Adafruit_BMP085.h>
#include <Adafruit_SHT31.h>
#include <StreamString.h>
#include <DallasTemperature.h>
#include <SparkFun_SCD30_Arduino_Library.h>
#include <TinyGPS++.h>
#include "./bmx280_i2c.h"
#include "./sps30_i2c.h"
#include "./dnms_i2c.h"

#include "./intl.h"

// static const char SENSORS_SOIL[] PROGMEM = "Soil";

#include "./utils.h"
#include "defines.h"
#include "ext_def.h"
#include "html-content.h"

static constexpr uint8_t MAX_SOIL_SENSOR_COUNT = 8;

/******************************************************************
 * The variables inside the cfg namespace are persistent          *
 * configuration values. They have defaults which can be          *
 * configured at compile-time via the ext_def.h file              *
 * They can be changed by the user via the web interface, the     *
 * changes are persisted to the flash and read back after reboot. *
 * Note that the names of these variables can't be easily changed *
 * as they are part of the json format used to persist the data.  *
 ******************************************************************/
namespace cfg
{
	unsigned debug = DEBUG;
	
	unsigned time_for_wifi_config = 600000;
	unsigned sending_intervall_ms = 145000;
	// Anzahl der Messungen je Sendeperiode, ueber die gemittelt wird. Der Abstand
	// zwischen den Messungen ergibt sich daraus und ist zugleich die Reaktionszeit
	// der Pumpensteuerung - siehe sample_spacing_ms().
	unsigned averaging_count = 6;
	unsigned soil_low_percentage = 58;
	unsigned soil_high_percentage = 70;
	unsigned soil_dry_raw_value = 500;
	unsigned soil_wet_raw_value = 200;
	unsigned soil_zone_1_sensor_count = SOIL_SENSOR_COUNT_DEFAULT;
	unsigned soil_zone_2_sensor_count = 0;
	unsigned pump_manual = 2; // Pump 1: 0=off, 1=on, 2=auto
	unsigned soil_zone_2_low_percentage = 58;
	unsigned soil_zone_2_high_percentage = 70;
	unsigned pump_2_manual = 2; // Pump 2: 0=off, 1=on, 2=auto
	unsigned pump_auto_max_minutes = 2;
	unsigned pump_auto_burst_minutes = 1;
	unsigned pump_auto_soak_minutes = 5;
	// [ZISTERNE-KRITISCH] Obergrenzen fuer den Betrieb aus einem begrenzten Vorrat.
	// Jeweils 0 = Funktion abgeschaltet (Verhalten wie vorher).
	unsigned pump_auto_max_minutes_24h = 30; // Tagesbudget je Pumpe in Minuten
	unsigned pump_manual_max_minutes = 15;   // Zwangsabschaltung im Handbetrieb
	unsigned pump_dry_run_minutes = 5;       // Pumpenlaufzeit ohne Feuchteanstieg bis zur Sperre
	unsigned pump_effect_min_percent = 3;    // minimaler Feuchteanstieg je Bewaesserungslauf
	char ota_password[LEN_CFG_PASSWORD]; // WLAN OTA update disabled (ArduinoOTA.begin() not called) while empty
	bool powersave;

	char current_lang[3];

	// credentials for basic auth of internal web server
	bool www_basicauth_enabled = WWW_BASICAUTH_ENABLED;
	char www_username[LEN_WWW_USERNAME];
	char www_password[LEN_CFG_PASSWORD];

	// wifi credentials
	char wlanssid[LEN_WLANSSID];
	char wlanpwd[LEN_CFG_PASSWORD];

	char static_ip[16];
	char static_subnet[16];
	char static_gateway[16];
	char static_dns[16];

	// credentials of the sensor in access point mode
	char fs_ssid[LEN_FS_SSID] = FS_SSID;
	char fs_pwd[LEN_CFG_PASSWORD] = FS_PWD;

	// (in)active sensors
	bool dht_read = DHT_READ;
	bool soil_read = SOIL_READ;
	bool htu21d_read = HTU21D_READ;
	bool ppd_read = PPD_READ;
	bool sds_read = SDS_READ;
	bool pms_read = PMS_READ;
	bool hpm_read = HPM_READ;
	bool npm_read = NPM_READ;
	bool npm_fulltime = NPM_FULLTIME;
	bool ips_read = IPS_READ;
	bool sps30_read = SPS30_READ;
	bool bmp_read = BMP_READ;
	bool bmx280_read = BMX280_READ;
	char height_above_sealevel[8] = "0";
	bool sht3x_read = SHT3X_READ;
	bool scd30_read = SCD30_READ;
	bool ds18b20_read = DS18B20_READ;
	bool dnms_read = DNMS_READ;
	char dnms_correction[LEN_DNMS_CORRECTION] = DNMS_CORRECTION;
	bool gps_read = GPS_READ;
	char temp_correction[LEN_TEMP_CORRECTION] = TEMP_CORRECTION;

	// send to "APIs"
	bool send2dusti = SEND2SENSORCOMMUNITY;
	bool send2madavi = SEND2MADAVI;
	bool send2sensemap = SEND2SENSEMAP;
	bool send2fsapp = SEND2FSAPP;
	bool send2aircms = SEND2AIRCMS;
	bool send2custom = SEND2CUSTOM;
	bool send2influx = SEND2INFLUX;
	bool send2csv = SEND2CSV;

	bool auto_update = AUTO_UPDATE;
	bool use_beta = USE_BETA;

	// (in)active displays
	bool has_display = HAS_DISPLAY; // OLED with SSD1306 and I2C
	bool has_sh1106 = HAS_SH1106;
	bool has_flipped_display = HAS_FLIPPED_DISPLAY;
	bool has_lcd1602 = HAS_LCD1602;
	bool has_lcd1602_27 = HAS_LCD1602_27;
	bool has_lcd2004 = HAS_LCD2004;
	bool has_lcd2004_27 = HAS_LCD2004_27;

	bool display_wifi_info = DISPLAY_WIFI_INFO;
	bool display_device_info = DISPLAY_DEVICE_INFO;

	// API settings
	bool ssl_madavi = SSL_MADAVI;
	bool ssl_dusti = SSL_SENSORCOMMUNITY;
	char senseboxid[LEN_SENSEBOXID] = SENSEBOXID;
	char sensemap_access_token[LEN_CFG_PASSWORD]; // leer = ohne Anmeldung senden
	char sensemap_id_sds_p1[LEN_SENSEMAP_ID];
	char sensemap_id_sds_p2[LEN_SENSEMAP_ID];
	char sensemap_id_temperature[LEN_SENSEMAP_ID];
	char sensemap_id_humidity[LEN_SENSEMAP_ID];
	char sensemap_id_bme280_temperature[LEN_SENSEMAP_ID];
	char sensemap_id_bme280_humidity[LEN_SENSEMAP_ID];
	char sensemap_id_bme280_pressure[LEN_SENSEMAP_ID];
	char sensemap_id_soil_humidity[LEN_SENSEMAP_ID];
	char sensemap_id_pump_state[LEN_SENSEMAP_ID];
	// Fuer die berechnete Aussenluftfeuchte, siehe aussenfeuchte(). Die openSenseMap
	// bekommt nicht den Datensatz, sondern eine eigene Liste aus Sensor-IDs - ohne
	// einen eigenen Schluessel kaeme der Wert dort nicht an.
	char sensemap_id_outdoor_humidity[LEN_SENSEMAP_ID];

	char host_influx[LEN_HOST_INFLUX];
	char url_influx[LEN_URL_INFLUX];
	unsigned port_influx = PORT_INFLUX;
	char user_influx[LEN_USER_INFLUX] = USER_INFLUX;
	char pwd_influx[LEN_PASS_INFLUX] = PWD_INFLUX;
	char measurement_name_influx[LEN_MEASUREMENT_NAME_INFLUX];
	bool ssl_influx = SSL_INFLUX;

	char host_custom[LEN_HOST_CUSTOM];
	char url_custom[LEN_URL_CUSTOM];
	bool ssl_custom = SSL_CUSTOM;
	unsigned port_custom = PORT_CUSTOM;
	char user_custom[LEN_USER_CUSTOM] = USER_CUSTOM;
	char pwd_custom[LEN_CFG_PASSWORD] = PWD_CUSTOM;

	void initNonTrivials(const char *id)
	{
		strcpy(cfg::current_lang, CURRENT_LANG);
		strcpy_P(www_username, WWW_USERNAME);
		strcpy_P(www_password, WWW_PASSWORD);
		strcpy_P(wlanssid, WLANSSID);
		strcpy_P(wlanpwd, WLANPWD);
		strcpy_P(host_custom, HOST_CUSTOM);
		strcpy_P(url_custom, URL_CUSTOM);
		strcpy_P(host_influx, HOST_INFLUX);
		strcpy_P(url_influx, URL_INFLUX);
		strcpy_P(measurement_name_influx, MEASUREMENT_NAME_INFLUX);

		if (!*fs_ssid)
		{
			strcpy(fs_ssid, SSID_BASENAME);
			strcat(fs_ssid, id);
		}
	}
}

#define JSON_BUFFER_SIZE 3500
// [KONFIG-KRITISCH] Eigener, groesserer Puffer fuer config.json.
// Der Datenpuffer oben traegt nur eine Messwertliste; die Konfiguration ist mit
// ueber 90 Schluesseln samt Passwoertern, Host-Namen und OpenSenseMap-IDs deutlich
// groesser. Lief der gemeinsame Puffer voll, verwarf ArduinoJson beim Schreiben
// stillschweigend Eintraege und beim Lesen schlug das Parsen mit NoMemory fehl -
// in beiden Faellen fielen Einstellungen auf die Compile-Vorgaben zurueck, etwa
// die Anzahl der Bodenfeuchtesensoren auf 0.
#define CONFIG_JSON_BUFFER_SIZE 6000
// Zuletzt benoetigte Groesse von config.json, fuer die Anzeige auf der Statusseite.
// Sichtbare Reserve ist die beste Vorsorge: Waechst die Konfiguration durch neue
// Schluessel an den Puffer heran, faellt das auf, bevor etwas verlorengeht.
static size_t config_json_used = 0;

LoggerConfig loggerConfigs[LoggerCount];

long int sample_count = 0;
bool htu21d_init_failed = false;
bool bmp_init_failed = false;
bool bmx280_init_failed = false;
// Rueckholungen des BMx280 seit dem Start und der letzte Befund dazu, fuer die
// Statusseite (siehe bmx280_wiederherstellen()).
unsigned long bmx280_rueckholungen = 0;
String bmx280_letzter_befund;
// Adresse, unter der der BMx280 zuletzt gefunden wurde, 0 = noch nie.
uint8_t bmx280_adresse = 0;
bool sht3x_init_failed = false;
bool scd30_init_failed = false;
bool dnms_init_failed = false;

#if defined(ESP8266)
ESP8266WebServer server(80);
#endif
#if defined(ESP32)
WebServer server(80);
#endif

// default IPv4 address (ex. 192.168.4.1)
const uint8_t default_ip_first_octet = 192;
const uint8_t default_ip_second_octet = 168;
const uint8_t default_ip_third_octet = 4;
const uint8_t default_ip_fourth_octet = 1;

bool gps_init_failed = false;
bool airrohr_selftest_failed = false;


#include "./airrohr-cfg.h"


/*****************************************************************
 * Variables for watering pump                          *
 *****************************************************************/
#define SOIL_PIN A0
static constexpr uint8_t SOIL_ADC_SAMPLE_COUNT = 4;

// Arduino's map() does integer (long) arithmetic internally and truncates any fractional
// part before the result is ever assigned to a float - this variant keeps full precision.
static float map_float(const float x, const float in_min, const float in_max, const float out_min, const float out_max)
{
	return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}

bool PUMP_STATE[2] = {false, false};
// Latches true whenever a pump turns on, independent of PUMP_STATE - a burst can start and
// end entirely between two send_now cycles (send interval and burst length are often similar),
// so sampling PUMP_STATE only at send time can miss it. Cleared after each reported cycle.
bool pump_active_since_last_report[2] = {false, false};
static constexpr unsigned long PUMP_AUTO_WINDOW_MS = 60UL * 60UL * 1000UL;
static constexpr unsigned long PUMP_AUTO_WINDOW_24H_MS = 24UL * 60UL * 60UL * 1000UL;
unsigned long pump_auto_window_started[2] = {0, 0};
unsigned long pump_auto_runtime[2] = {0, 0};
unsigned long pump_auto_window_started_24h[2] = {0, 0};
unsigned long pump_auto_runtime_24h[2] = {0, 0};
unsigned long pump_auto_started[2] = {0, 0};
bool pump_auto_active[2] = {false, false};
unsigned long pump_soak_started[2] = {0, 0};
bool pump_soaking[2] = {false, false};

// [ZISTERNE-KRITISCH] Zustand der zusaetzlichen Schutzmechanismen.
unsigned long pump_manual_started[2] = {0, 0};
bool pump_manual_running[2] = {false, false};
bool pump_manual_timed_out[2] = {false, false};
unsigned long pump_dry_runtime[2] = {0, 0};
bool pump_dry_lock[2] = {false, false};

// [ZISTERNE-KRITISCH] Wirksamkeitspruefung je Bewaesserungslauf.
// Die Bodenfeuchte wird beim Einschalten der Pumpe festgehalten und nach Ablauf
// der Einsickerzeit erneut gemessen. Die Unterscheidung der beiden Fehlerbilder
// ist nicht nur informativ, sie hat unterschiedliche Folgen:
//
//   ZuGering    - es kommt Wasser an, nur zu wenig. Die Pumpe foerdert und wird
//                 dabei gekuehlt, ist also nicht gefaehrdet. Ursachen sind meist
//                 verstopfte Tropfer, zu kurze Laufzeit oder ein zu tief
//                 sitzender Sensor. Es wird nur gewarnt, nicht gesperrt.
//   KeinAnstieg - es kommt gar nichts an. Die Pumpe laeuft trocken und wird
//                 binnen Minuten zerstoert. Nur dieser Fall zaehlt auf die
//                 Trockenlaufsperre.
enum class PumpEffect : uint8_t
{
	Unbekannt = 0,
	Wirksam = 1,
	ZuGering = 2,
	KeinAnstieg = 3
};
PumpEffect pump_effect[2] = {PumpEffect::Unbekannt, PumpEffect::Unbekannt};
float pump_effect_start[2] = {-1.0f, -1.0f};
float pump_effect_delta[2] = {0.0f, 0.0f};
unsigned long pump_effect_burst_ms[2] = {0, 0};
bool pump_effect_pending[2] = {false, false};
unsigned long pump_effect_due[2] = {0, 0};
// Unterhalb dieser Schwelle ist ein Anstieg nicht vom Rauschen des ESP-ADC zu
// unterscheiden und gilt deshalb als "kein Anstieg".
static constexpr float PUMP_EFFECT_NOISE_PERCENT = 0.5f;
// Mindestwartezeit bis zur Nachmessung, auch wenn keine Sickerpause gesetzt ist.
static constexpr unsigned long PUMP_EFFECT_MIN_WAIT_MS = 60UL * 1000UL;

// Why a pump is currently in its reported on/off state, for the status display.
enum class PumpAutoReason : uint8_t
{
	ManualOff,
	ManualOn,
	NoSensor,
	Running,
	Soak,
	AboveHigh,
	BetweenThresholds,
	HourlyLimit,
	// [ZISTERNE-KRITISCH]
	ManualTimeout,
	DailyLimit,
	DryRunLock,
	// Ausgangszustand bis zur ersten Bodenfeuchtemessung. Ohne eigenen Wert stand
	// hier ManualOff, sodass die Werteseite direkt nach dem Start "aus (manuell)"
	// meldete, obwohl die Automatik aktiv war.
	KeineMessung
};
PumpAutoReason pump_reason[2] = {PumpAutoReason::KeineMessung, PumpAutoReason::KeineMessung};

// Short rolling history of recent in-range readings per sensor, used to show a
// time-based mean/standard deviation on the values page (a single instantaneous
// reading has no meaningful spread to report).
// Summen der laufenden Sendeperiode fuer die gemittelten Messwerte. Nur gelungene
// Messungen gehen ein - ein Fehlschlag darf den Mittelwert nicht verfaelschen.
// last_value_* traegt jeweils den laufenden Mittelwert, nicht die Einzelmessung:
// So nutzen Werteseite, Datensatz und openSenseMap ohne weiteres Zutun denselben
// Wert, und was angezeigt wird, ist auch das, was hinausgeht.
float avg_sum_BMX280_T = 0.0f, avg_sum_BMX280_P = 0.0f, avg_sum_BME280_H = 0.0f;
uint8_t avg_n_BMX280 = 0;
float avg_sum_DHT_T = 0.0f, avg_sum_DHT_H = 0.0f;
uint8_t avg_n_DHT = 0;
// Jeweils die letzte Einzelmessung. last_value_* traegt den Mittelwert und geht an
// die Server; diese hier stehen daneben auf der Werteseite und im Protokoll, damit
// erkennbar bleibt, wie stark die Einzelwerte um das Mittel streuen.
float single_BMX280_T = -128.0f, single_BMX280_P = -1.0f, single_BME280_H = -1.0f;
float single_DHT_T = -128.0f, single_DHT_H = -1.0f;
// Bereits gelaufene Messrunden der aktuellen Sendeperiode.
uint8_t sample_rounds_done = 0;

static void reset_averages()
{
	avg_sum_BMX280_T = avg_sum_BMX280_P = avg_sum_BME280_H = 0.0f;
	avg_n_BMX280 = 0;
	avg_sum_DHT_T = avg_sum_DHT_H = 0.0f;
	avg_n_DHT = 0;
}

// Obergrenze der einstellbaren Mittelungszahl. Der Verlaufspuffer wird fest in
// dieser Groesse angelegt: bei MAX_SOIL_SENSOR_COUNT Sensoren sind das 640 Byte.
static constexpr uint8_t AVERAGING_COUNT_MAX = 20;
float soil_history[MAX_SOIL_SENSOR_COUNT][AVERAGING_COUNT_MAX] = {};

// Eingestellte Mittelungszahl, auf den gueltigen Bereich begrenzt. Ein Wert von 0
// aus einer beschaedigten Konfiguration wuerde sonst durch null teilen lassen.
static uint8_t averaging_count()
{
	if (cfg::averaging_count < 1)
	{
		return 1;
	}
	if (cfg::averaging_count > AVERAGING_COUNT_MAX)
	{
		return AVERAGING_COUNT_MAX;
	}
	return (uint8_t)cfg::averaging_count;
}

// Spielraum am Ende jeder Sendeperiode, zusaetzlich zum Lesefenster des SDS011:
// Platz fuer eine volle Messrunde (schlimmstenfalls rund 0,7 s, bestimmt vom DHT22)
// und fuer die Schleifenlatenz durch Webserver, MDNS und NTP.
static constexpr unsigned long SEND_RESERVE_EXTRA_MS = 2000;

// Abstand zwischen zwei Messrunden. Die Messungen verteilen sich gleichmaessig ueber
// die Sendeperiode und sind vor deren Ende abgeschlossen, damit beim Senden ein
// vollstaendiger Satz vorliegt. Der Abstand ist zugleich die Reaktionszeit der
// Pumpensteuerung, denn sie laeuft in der Messrunde mit.
static unsigned long sample_spacing_ms()
{
	const uint8_t anzahl = averaging_count();
	const unsigned long reserve = (cfg::sds_read ? READINGTIME_SDS_MS : 0) + SEND_RESERVE_EXTRA_MS;
	unsigned long nutzbar = cfg::sending_intervall_ms;
	// Die Reserve nur abziehen, solange danach ein brauchbarer Takt uebrig bleibt -
	// bei sehr kurzem Sendeintervall waere das Ergebnis sonst null oder negativ.
	if (nutzbar > reserve + (unsigned long)anzahl * 500UL)
	{
		nutzbar -= reserve;
	}
	const unsigned long abstand = nutzbar / anzahl;
	return abstand < 500UL ? 500UL : abstand;
}
// Position im laufenden Messzyklus, 0..averaging_count(). Sie wird auf der Werteseite
// als n angezeigt und zaehlt jede Messung mit, auch eine verworfene - sonst stuende
// der Zaehler bei einem Sensor ausserhalb des Kalibrierbereichs dauerhaft still und
// liesse nicht erkennen, ob ueberhaupt gemessen wird.
uint8_t soil_cycle_pos[MAX_SOIL_SENSOR_COUNT] = {};
// Anzahl der gueltigen Werte im laufenden Zyklus - die Datenbasis von Mittelwert und
// Streuung. Verworfene Messungen gehen hier bewusst nicht ein.
uint8_t soil_history_count[MAX_SOIL_SENSOR_COUNT] = {};

static void soil_history_stats(const uint8_t sensor_index, float &mean, float &stddev)
{
	const uint8_t n = soil_history_count[sensor_index];
	if (n == 0)
	{
		mean = 0;
		stddev = 0;
		return;
	}
	float sum = 0;
	for (uint8_t i = 0; i < n; ++i)
	{
		sum += soil_history[sensor_index][i];
	}
	mean = sum / n;
	float variance_sum = 0;
	for (uint8_t i = 0; i < n; ++i)
	{
		const float diff = soil_history[sensor_index][i] - mean;
		variance_sum += diff * diff;
	}
	stddev = sqrt(variance_sum / n);
}

// Blockweise Mittelung: Der Mittelwert waechst ueber 1, 2, ... averaging_count()
// Messungen, danach beginnt die naechste Messung einen neuen Zyklus bei eins.
// Ein gleitendes Fenster waere hier irrefuehrend - dort beruhte die Anzeige bei 1/6
// auf denselben sechs Werten wie bei 6/6, die Angabe n haette also nichts ueber die
// Datenbasis ausgesagt.
// Jede Messung zaehlt den Zyklus weiter, aber nur ein Wert innerhalb des
// Kalibrierbereichs geht in Mittelwert und Streuung ein. So laeuft der Zaehler auch
// bei einem Sensor sichtbar mit, dessen Werte saemtlich verworfen werden, ohne dass
// diese Werte die Statistik verfaelschen.
static void soil_cycle_advance(const uint8_t sensor_index, const bool valid, const float value)
{
	++soil_cycle_pos[sensor_index];
	if (valid && soil_history_count[sensor_index] < AVERAGING_COUNT_MAX)
	{
		soil_history[sensor_index][soil_history_count[sensor_index]] = value;
		++soil_history_count[sensor_index];
	}
}

// Den Zyklus setzt der Beginn der Sendeperiode zurueck, nicht der Zaehlerstand.
// Sonst liefe er aus dem Tritt, sobald einmal eine Messrunde ausfaellt: Der Zyklus
// waere dann erst mitten in der naechsten Periode voll.
static void reset_soil_cycle()
{
	for (uint8_t i = 0; i < MAX_SOIL_SENSOR_COUNT; ++i)
	{
		soil_cycle_pos[i] = 0;
		soil_history_count[i] = 0;
	}
}

const char DBG_TXT_SOIL[] PROGMEM = "Soil humidity (%): ";

static unsigned long pump_auto_max_runtime_ms()
{
	return cfg::pump_auto_max_minutes * 60UL * 1000UL;
}

static unsigned long pump_auto_burst_max_runtime_ms()
{
	return cfg::pump_auto_burst_minutes * 60UL * 1000UL;
}

static unsigned long pump_auto_soak_ms()
{
	return cfg::pump_auto_soak_minutes * 60UL * 1000UL;
}

// [ZISTERNE-KRITISCH] Umrechnung der neuen Obergrenzen.
static unsigned long pump_auto_max_runtime_24h_ms()
{
	return cfg::pump_auto_max_minutes_24h * 60UL * 1000UL;
}

static unsigned long pump_manual_max_ms()
{
	return cfg::pump_manual_max_minutes * 60UL * 1000UL;
}

static unsigned long pump_dry_run_limit_ms()
{
	return cfg::pump_dry_run_minutes * 60UL * 1000UL;
}

// Wie lange nach dem Ende eines Laufs gewartet wird, bevor nachgemessen wird.
// Ohne diese Pause wuerde am Sensor gemessen, bevor das Wasser ihn erreicht hat.
static unsigned long pump_effect_wait_ms()
{
	const unsigned long sickern = pump_auto_soak_ms();
	return sickern > PUMP_EFFECT_MIN_WAIT_MS ? sickern : PUMP_EFFECT_MIN_WAIT_MS;
}

// Warnhinweis fuer die Werteseite, leer solange der letzte Lauf gewirkt hat.
static String pump_effect_warnung(const uint8_t pump_index)
{
	switch (pump_effect[pump_index])
	{
	case PumpEffect::ZuGering:
		return String(F("WARNUNG: Anstieg nur ")) + String(pump_effect_delta[pump_index], 1) +
			F(" %, gefordert ") + String(cfg::pump_effect_min_percent) + F(" %");
	case PumpEffect::KeinAnstieg:
		return F("WARNUNG: kein Feuchteanstieg - kommt Wasser an?");
	default:
		return emptyString;
	}
}

// Tagesbudget inklusive des gerade laufenden Bursts - ohne diesen Anteil
// koennte eine einzelne lange Laufzeit das Budget beliebig ueberschreiten.
static bool pump_daily_budget_exhausted(const uint8_t pump_index)
{
	if (cfg::pump_auto_max_minutes_24h == 0)
	{
		return false;
	}
	unsigned long verbraucht = pump_auto_runtime_24h[pump_index];
	if (pump_auto_active[pump_index])
	{
		verbraucht += millis() - pump_auto_started[pump_index];
	}
	return verbraucht >= pump_auto_max_runtime_24h_ms();
}

static unsigned long remaining_automatic_pump_runtime(const uint8_t pump_index)
{
	const unsigned long maximum = pump_auto_max_runtime_ms();
	return pump_auto_runtime[pump_index] >= maximum ? 0 : maximum - pump_auto_runtime[pump_index];
}

// True while a pump must stay off to let a previous watering burst soak into
// the soil before the (deeper) sensor can reflect the result - prevents the
// controller from immediately starting another full burst right after one ends.
static bool pump_in_soak(const uint8_t pump_index)
{
	return pump_soaking[pump_index] && millis() - pump_soak_started[pump_index] < pump_auto_soak_ms();
}

static unsigned long remaining_soak_ms(const uint8_t pump_index)
{
	if (!pump_in_soak(pump_index))
	{
		return 0;
	}
	const unsigned long elapsed = millis() - pump_soak_started[pump_index];
	return pump_auto_soak_ms() - elapsed;
}

static bool second_pump_available()
{
	// [ZISTERNE-KRITISCH] DS18B20 belegt ueber ONEWIRE_PIN denselben D7 wie Pumpe 2.
	// Ohne diese Pruefung wuerde der OneWire-Treiber den Relaisausgang bitbangen.
	return !cfg::dht_read && !cfg::ds18b20_read;
}

static void stop_pump(const uint8_t pump_index, const uint8_t pump_pin)
{
	if (pump_auto_active[pump_index])
	{
		const unsigned long elapsed = millis() - pump_auto_started[pump_index];
		const unsigned long remaining = remaining_automatic_pump_runtime(pump_index);
		pump_auto_runtime[pump_index] += elapsed < remaining ? elapsed : remaining;
		pump_auto_runtime_24h[pump_index] += elapsed;
		// [ZISTERNE-KRITISCH] Laufzeit zunaechst nur vormerken. Ob sie auf das
		// Trockenlaufkonto zaehlt, entscheidet die Nachmessung - ein Lauf, der
		// Wasser gebracht hat, darf nicht zur Sperre beitragen.
		pump_effect_burst_ms[pump_index] += elapsed;
		pump_effect_pending[pump_index] = true;
		pump_effect_due[pump_index] = millis() + pump_effect_wait_ms();
	}
	digitalWrite(pump_pin, HIGH);
	PUMP_STATE[pump_index] = false;
	pump_auto_active[pump_index] = false;
}

static void update_automatic_pump_limits()
{
	const unsigned long now = millis();
	const uint8_t pump_pins[] = {PUMP_1_PIN, PUMP_2_PIN};
	for (uint8_t pump_index = 0; pump_index < 2; ++pump_index)
	{
		// [ZISTERNE-KRITISCH] Zwangsabschaltung im Handbetrieb.
		// Der Handbetrieb loescht pump_auto_active und entzieht sich damit saemtlichen
		// Automatikgrenzen. Diese Pruefung laeuft deshalb hier, unabhaengig von
		// fetchSensorSoil() - sie greift auch, wenn die Bodenfeuchte abgeschaltet ist.
		{
			const unsigned manuell = (pump_index == 0) ? cfg::pump_manual : cfg::pump_2_manual;
			const bool zone_nutzbar = (pump_index == 0) || second_pump_available();
			if (manuell == 1 && zone_nutzbar && cfg::pump_manual_max_minutes > 0)
			{
				if (!pump_manual_running[pump_index])
				{
					pump_manual_running[pump_index] = true;
					pump_manual_started[pump_index] = now;
				}
				else if (!pump_manual_timed_out[pump_index] &&
					now - pump_manual_started[pump_index] >= pump_manual_max_ms())
				{
					pump_manual_timed_out[pump_index] = true;
					digitalWrite(pump_pins[pump_index], HIGH);
					PUMP_STATE[pump_index] = false;
					pump_reason[pump_index] = PumpAutoReason::ManualTimeout;
					debug_outln(String(F("Pumpe Bereich ")) + String(pump_index + 1) +
						F(": Handbetrieb nach ") + String(cfg::pump_manual_max_minutes) +
						F(" Minuten zwangsweise abgeschaltet."), DEBUG_ERROR);
				}
			}
			else if (manuell != 1)
			{
				pump_manual_running[pump_index] = false;
				pump_manual_timed_out[pump_index] = false;
			}
		}

		if (pump_auto_window_started[pump_index] == 0 || now - pump_auto_window_started[pump_index] >= PUMP_AUTO_WINDOW_MS)
		{
			pump_auto_window_started[pump_index] = now;
			pump_auto_runtime[pump_index] = 0;
			if (pump_auto_active[pump_index])
			{
				pump_auto_started[pump_index] = now;
			}
		}
		if (pump_auto_window_started_24h[pump_index] == 0 || now - pump_auto_window_started_24h[pump_index] >= PUMP_AUTO_WINDOW_24H_MS)
		{
			pump_auto_window_started_24h[pump_index] = now;
			pump_auto_runtime_24h[pump_index] = 0;
		}
		if (pump_auto_active[pump_index] && now - pump_auto_started[pump_index] >= remaining_automatic_pump_runtime(pump_index))
		{
			pump_auto_runtime[pump_index] = pump_auto_max_runtime_ms();
			stop_pump(pump_index, pump_pins[pump_index]);
			pump_reason[pump_index] = PumpAutoReason::HourlyLimit;
			debug_outln_info(String(F("Pumpe Bereich ")) + String(pump_index + 1) + F(": Automatiklimit von ") +
				String(cfg::pump_auto_max_minutes) + F(" Minuten pro Stunde erreicht."));
			continue;
		}
		// [ZISTERNE-KRITISCH] Tagesbudget durchsetzen, nicht nur anzeigen.
		if (pump_auto_active[pump_index] && pump_daily_budget_exhausted(pump_index))
		{
			stop_pump(pump_index, pump_pins[pump_index]);
			pump_reason[pump_index] = PumpAutoReason::DailyLimit;
			debug_outln(String(F("Pumpe Bereich ")) + String(pump_index + 1) +
				F(": Tagesbudget von ") + String(cfg::pump_auto_max_minutes_24h) +
				F(" Minuten erschöpft."), DEBUG_ERROR);
			continue;
		}
		if (pump_auto_active[pump_index] && now - pump_auto_started[pump_index] >= pump_auto_burst_max_runtime_ms())
		{
			stop_pump(pump_index, pump_pins[pump_index]);
			pump_soaking[pump_index] = true;
			pump_soak_started[pump_index] = now;
			pump_reason[pump_index] = PumpAutoReason::Soak;
			debug_outln_info(String(F("Pumpe Bereich ")) + String(pump_index + 1) + F(": Bewässerungsintervall von ") +
				String(cfg::pump_auto_burst_minutes) + F(" Minuten erreicht, Pause zum Einsickern (") +
				String(cfg::pump_auto_soak_minutes) + F(" Minuten)."));
		}
		if (pump_soaking[pump_index] && now - pump_soak_started[pump_index] >= pump_auto_soak_ms())
		{
			pump_soaking[pump_index] = false;
			debug_outln_info(String(F("Pumpe Bereich ")) + String(pump_index + 1) + F(": Einsickerpause beendet."));
		}
	}
}

static unsigned long current_automatic_pump_runtime(const uint8_t pump_index)
{
	unsigned long runtime = pump_auto_runtime[pump_index];
	if (pump_auto_active[pump_index])
	{
		const unsigned long elapsed = millis() - pump_auto_started[pump_index];
		const unsigned long remaining = runtime >= pump_auto_max_runtime_ms() ? 0 : pump_auto_max_runtime_ms() - runtime;
		runtime += elapsed < remaining ? elapsed : remaining;
	}
	return runtime;
}

static unsigned long current_automatic_pump_runtime_24h(const uint8_t pump_index)
{
	unsigned long runtime = pump_auto_runtime_24h[pump_index];
	if (pump_auto_active[pump_index])
	{
		runtime += millis() - pump_auto_started[pump_index];
	}
	return runtime;
}

static String pump_reason_text(const uint8_t pump_index)
{
	const unsigned low_percentage = (pump_index == 0) ? cfg::soil_low_percentage : cfg::soil_zone_2_low_percentage;
	// Die untere Schwelle loest den Lauf aus, die obere beendet ihn.
	const unsigned high_percentage = (pump_index == 0) ? cfg::soil_high_percentage : cfg::soil_zone_2_high_percentage;
	switch (pump_reason[pump_index])
	{
	case PumpAutoReason::ManualOff:
		return F("aus (abgeschaltet)");
	case PumpAutoReason::ManualOn:
		return F("an (Handbetrieb)");
	case PumpAutoReason::NoSensor:
		return F("aus (Bodenfeuchte ungültig)");
	case PumpAutoReason::Running:
		return String(F("an (<Schwelle von ")) + String(low_percentage) + F(" %)");
	case PumpAutoReason::Soak:
		return String(F("aus (Sickerpause, noch ")) + String(remaining_soak_ms(pump_index) / 1000) + F(" s)");
	case PumpAutoReason::AboveHigh:
		// Bewusst die untere Schwelle: An ihr liest man ab, ob gewaessert wird.
		// Dieser Zweig greift zwar erst oberhalb der oberen Schwelle, dann liegt der
		// Wert aber ohnehin auch ueber der unteren - beide Angaben waeren richtig.
		return String(F("aus (>Schwelle von ")) + String(low_percentage) + F(" %)");
	case PumpAutoReason::BetweenThresholds:
		return String(F("aus (zwischen ")) + String(low_percentage) + F(" und ") +
			String(high_percentage) + F(" %)");
	case PumpAutoReason::HourlyLimit:
		return String(F("aus (Stundenlimit von ")) + String(cfg::pump_auto_max_minutes) + F(" Min. erreicht)");
	case PumpAutoReason::ManualTimeout:
		return String(F("aus (Handbetrieb nach ")) + String(cfg::pump_manual_max_minutes) + F(" Min. beendet)");
	case PumpAutoReason::DailyLimit:
		return String(F("aus (Tagesbudget von ")) + String(cfg::pump_auto_max_minutes_24h) + F(" Min. erschöpft)");
	case PumpAutoReason::DryRunLock:
		return F("GESPERRT (keine Feuchtezunahme - Zisterne leer?)");
	case PumpAutoReason::KeineMessung:
		return F("aus (noch keine Messung)");
	}
	return F("aus");
}

/*****************************************************************
 * Variables for Noise Measurement DNMS                          *
 *****************************************************************/
float last_value_dnms_laeq = -1.0;
float last_value_dnms_la_min = -1.0;
float last_value_dnms_la_max = -1.0;

/*****************************************************************
 * Display definitions                                           *
 *****************************************************************/
SSD1306 *oled_ssd1306 = nullptr;
SH1106 *oled_sh1106 = nullptr;
LiquidCrystal_I2C *lcd_1602 = nullptr;
LiquidCrystal_I2C *lcd_2004 = nullptr;
const uint8_t lcd_1602_default_i2c_address = 0x3f;
const uint8_t lcd_1602_alternate_i2c_address = 0x27;
const uint8_t lcd_1602_columns = 16;
const uint8_t lcd_1602_rows = 2;
const uint8_t lcd_2004_default_i2c_address = 0x3f;
const uint8_t lcd_2004_alternate_i2c_address =  0x27;
const uint8_t lcd_2004_columns = 20;
const uint8_t lcd_2004_rows = 4;

/*****************************************************************
 * Serial declarations                                           *
 *****************************************************************/
#if defined(ESP8266)
SoftwareSerial serialSDS;
SoftwareSerial *serialGPS;
SoftwareSerial serialNPM;
SoftwareSerial serialIPS;
#endif
#if defined(ESP32)
#define serialSDS (Serial1)
#define serialGPS (&(Serial2))
#define serialNPM (Serial1)
#define serialIPS (Serial1)
#endif

/*****************************************************************
 * DHT declaration                                               *
 *****************************************************************/
DHT dht(ONEWIRE_PIN, DHT_TYPE);

/*****************************************************************
 * HTU21D declaration                                            *
 *****************************************************************/
Adafruit_HTU21DF htu21d;

/*****************************************************************
 * BMP declaration                                               *
 *****************************************************************/
Adafruit_BMP085 bmp;

/*****************************************************************
 * BMP/BME280 declaration                                        *
 *****************************************************************/
BMX280 bmx280;
const uint8_t bmx280_default_i2c_address = 0x77;
const uint8_t bmx280_alternate_i2c_address = 0x76;

/*****************************************************************
 * SHT3x declaration                                             *
 *****************************************************************/
Adafruit_SHT31 sht3x;

/*****************************************************************
 * DS18B20 declaration                                            *
 *****************************************************************/
OneWire oneWire;
DallasTemperature ds18b20(&oneWire);

/*****************************************************************
 * SCD30 declaration                                             *
 *****************************************************************/
SCD30 scd30;

/*****************************************************************
 * GPS declaration                                               *
 *****************************************************************/
TinyGPSPlus gps;

/*****************************************************************
 * Variable Definitions for PPD24NS                              *
 * P1 for PM10 & P2 for PM25                                     *
 *****************************************************************/

boolean trigP1 = false;
boolean trigP2 = false;
unsigned long trigOnP1;
unsigned long trigOnP2;

unsigned long lowpulseoccupancyP1 = 0;
unsigned long lowpulseoccupancyP2 = 0;

bool send_now = false;
unsigned long starttime;
unsigned long time_point_device_start_ms;
unsigned long starttime_SDS;
unsigned long starttime_GPS;
unsigned long starttime_NPM;
unsigned long starttime_IPS;
unsigned long starttime_SOIL;
unsigned long act_micro;
unsigned long act_milli;
unsigned long last_micro = 0;
unsigned long min_micro = 1000000000;
unsigned long max_micro = 0;

bool is_SDS_running = true;
enum
{
	SDS_REPLY_HDR = 10,
	SDS_REPLY_BODY = 8
} SDS_waiting_for;

// To read NPM responses
enum
{
	NPM_REPLY_HEADER_16 = 16,
	NPM_REPLY_STATE_16 = 14,
	NPM_REPLY_BODY_16 = 13,
	NPM_REPLY_CHECKSUM_16 = 1
} NPM_waiting_for_16; //for concentration

enum
{
	NPM_REPLY_HEADER_4 = 4,
	NPM_REPLY_STATE_4 = 2,
	NPM_REPLY_CHECKSUM_4 = 1
} NPM_waiting_for_4; //for change


enum
{
	NPM_REPLY_HEADER_6 = 6,
	NPM_REPLY_STATE_6 = 4,
	NPM_REPLY_DATA_6 = 3,
	NPM_REPLY_CHECKSUM_6 = 1
} NPM_waiting_for_6; // for version

enum
{
	NPM_REPLY_HEADER_8 = 8,
	NPM_REPLY_STATE_8 = 6,
	NPM_REPLY_BODY_8 = 5,
	NPM_REPLY_CHECKSUM_8 = 1
} NPM_waiting_for_8; // for temperature/humidity


//ENUM POUR IPS??

String current_state_npm;
String current_th_npm;

bool is_PMS_running = true;
bool is_HPM_running = true;
bool is_NPM_running = false;
bool is_IPS_running;

unsigned long sending_time = 0;
unsigned long last_update_attempt;
int last_update_returncode;
int last_sendData_returncode;

float last_value_BMP_T = -128.0;
float last_value_BMP_P = -1.0;
float last_value_BMX280_T = -128.0;
float last_value_BMX280_P = -1.0;
float last_value_BME280_H = -1.0;
float last_value_DHT_T = -128.0;
float last_value_DHT_H = -1.0;
float last_value_SOIL_S[MAX_SOIL_SENSOR_COUNT] = {};
int last_value_SOIL_RAW[MAX_SOIL_SENSOR_COUNT] = {};
bool soil_raw_value_out_of_range[MAX_SOIL_SENSOR_COUNT] = {};
float last_value_DS18B20_T = -1.0;
float last_value_HTU21D_T = -128.0;
float last_value_HTU21D_H = -1.0;
float last_value_SHT3X_T = -128.0;
float last_value_SHT3X_H = -1.0;
float last_value_SCD30_T = -128.0;
float last_value_SCD30_H = -1.0;
uint16_t last_value_SCD30_CO2 = 0;

uint32_t sds_pm10_sum = 0;
uint32_t sds_pm25_sum = 0;
uint32_t sds_val_count = 0;
uint32_t sds_pm10_max = 0;
uint32_t sds_pm10_min = 20000;
uint32_t sds_pm25_max = 0;
uint32_t sds_pm25_min = 20000;

int pms_pm1_sum = 0;
int pms_pm10_sum = 0;
int pms_pm25_sum = 0;
int pms_val_count = 0;
int pms_pm1_max = 0;
int pms_pm1_min = 20000;
int pms_pm10_max = 0;
int pms_pm10_min = 20000;
int pms_pm25_max = 0;
int pms_pm25_min = 20000;

int hpm_pm10_sum = 0;
int hpm_pm25_sum = 0;
int hpm_val_count = 0;
int hpm_pm10_max = 0;
int hpm_pm10_min = 20000;
int hpm_pm25_max = 0;
int hpm_pm25_min = 20000;

uint32_t npm_pm1_sum = 0;
uint32_t npm_pm10_sum = 0;
uint32_t npm_pm25_sum = 0;
uint32_t npm_pm1_sum_pcs = 0;
uint32_t npm_pm10_sum_pcs = 0;
uint32_t npm_pm25_sum_pcs = 0;
uint16_t npm_val_count = 0;
uint16_t npm_pm1_max = 0;
uint16_t npm_pm1_min = 20000;
uint16_t npm_pm10_max = 0;
uint16_t npm_pm10_min = 20000;
uint16_t npm_pm25_max = 0;
uint16_t npm_pm25_min = 20000;
uint16_t npm_pm1_max_pcs = 0;
uint16_t npm_pm1_min_pcs = 60000;
uint16_t npm_pm10_max_pcs = 0;
uint16_t npm_pm10_min_pcs = 60000;
uint16_t npm_pm25_max_pcs = 0;
uint16_t npm_pm25_min_pcs = 60000;

float ips_pm01_sum = 0;
float ips_pm03_sum = 0;
float ips_pm05_sum = 0;
float ips_pm1_sum = 0;
float ips_pm25_sum = 0;
float ips_pm5_sum = 0;
float ips_pm10_sum = 0;
unsigned long ips_pm01_sum_pcs = 0;
unsigned long ips_pm03_sum_pcs = 0;
unsigned long ips_pm05_sum_pcs = 0;
unsigned long ips_pm1_sum_pcs = 0;
unsigned long ips_pm25_sum_pcs = 0;
unsigned long ips_pm5_sum_pcs = 0;
unsigned long ips_pm10_sum_pcs = 0;
uint16_t ips_val_count = 0;
float ips_pm01_max = 0;
float ips_pm01_min = 200;
float ips_pm03_max = 0;
float ips_pm03_min = 200;
float ips_pm05_max = 0;
float ips_pm05_min = 200;
float ips_pm1_max = 0;
float ips_pm1_min = 200;
float ips_pm25_max = 0;
float ips_pm25_min = 200;
float ips_pm5_max = 0;
float ips_pm5_min = 200;
float ips_pm10_max = 0;
float ips_pm10_min = 200;
unsigned long ips_pm01_max_pcs = 0;
unsigned long  ips_pm01_min_pcs = 4000000000;
unsigned long  ips_pm03_max_pcs = 0;
unsigned long  ips_pm03_min_pcs = 4000000000;
unsigned long  ips_pm05_max_pcs = 0;
unsigned long  ips_pm05_min_pcs = 4000000000;
unsigned long  ips_pm1_max_pcs = 0;
unsigned long  ips_pm1_min_pcs = 4000000000;
unsigned long  ips_pm25_max_pcs = 0;
unsigned long  ips_pm25_min_pcs = 4000000000;
unsigned long  ips_pm5_max_pcs = 0;
unsigned long ips_pm5_min_pcs = 4000000000;
unsigned long  ips_pm10_max_pcs = 0;
unsigned long  ips_pm10_min_pcs = 4000000000;

float last_value_SPS30_P0 = -1.0;
float last_value_SPS30_P1 = -1.0;
float last_value_SPS30_P2 = -1.0;
float last_value_SPS30_P4 = -1.0;
float last_value_SPS30_N05 = -1.0;
float last_value_SPS30_N1 = -1.0;
float last_value_SPS30_N25 = -1.0;
float last_value_SPS30_N4 = -1.0;
float last_value_SPS30_N10 = -1.0;
float last_value_SPS30_TS = -1.0;
float value_SPS30_P0 = 0.0;
float value_SPS30_P1 = 0.0;
float value_SPS30_P2 = 0.0;
float value_SPS30_P4 = 0.0;
float value_SPS30_N05 = 0.0;
float value_SPS30_N1 = 0.0;
float value_SPS30_N25 = 0.0;
float value_SPS30_N4 = 0.0;
float value_SPS30_N10 = 0.0;
float value_SPS30_TS = 0.0;

uint16_t SPS30_measurement_count = 0;
unsigned long SPS30_read_counter = 0;
unsigned long SPS30_read_error_counter = 0;
unsigned long SPS30_read_timer = 0;
bool sps30_init_failed = false;

float last_value_PPD_P1 = -1.0;
float last_value_PPD_P2 = -1.0;
float last_value_SDS_P1 = -1.0;
float last_value_SDS_P2 = -1.0;
float last_value_PMS_P0 = -1.0;
float last_value_PMS_P1 = -1.0;
float last_value_PMS_P2 = -1.0;
float last_value_HPM_P1 = -1.0;
float last_value_HPM_P2 = -1.0;
float last_value_NPM_P0 = -1.0;
float last_value_NPM_P1 = -1.0;
float last_value_NPM_P2 = -1.0;
float last_value_NPM_N1 = -1.0;
float last_value_NPM_N10 = -1.0;
float last_value_NPM_N25 = -1.0;

float last_value_IPS_P0 = -1.0; //PM1
float last_value_IPS_P1 = -1.0;	//PM10
float last_value_IPS_P2 = -1.0;	//PM2.5
float last_value_IPS_P01 = -1.0; //PM0.1
float last_value_IPS_P03 = -1.0; //PM0.3 //ATTENTION P4 = PM4 POUR SPS30
float last_value_IPS_P05 = -1.0; //PM0.5
float last_value_IPS_P5 = -1.0; //PM5
float last_value_IPS_N1 = -1.0;
float last_value_IPS_N10 = -1.0;
float last_value_IPS_N25 = -1.0;
float last_value_IPS_N01 = -1.0;
float last_value_IPS_N03 = -1.0; //ATTENTION P4 = PM4 POUR SPS30
float last_value_IPS_N05 = -1.0;
float last_value_IPS_N5 = -1.0;

float last_value_GPS_alt = -1000.0;
double last_value_GPS_lat = -200.0;
double last_value_GPS_lon = -200.0;
String last_value_GPS_timestamp;
String last_data_string;
int last_signal_strength;
int last_disconnect_reason;

String esp_chipid;
String esp_mac_id;
String last_value_SDS_version;
String last_value_NPM_version;
String last_value_IPS_version;

unsigned long SDS_error_count;
unsigned long NPM_error_count;
unsigned long IPS_error_count;
unsigned long WiFi_error_count;

unsigned long last_page_load = millis();

bool wificonfig_loop = false;
uint8_t sntp_time_set;

unsigned long count_sends = 0;
unsigned long last_display_millis = 0;
uint8_t next_display_count = 0;

struct struct_wifiInfo
{
	char ssid[LEN_WLANSSID];
	uint8_t encryptionType;
	int32_t RSSI;
	int32_t channel;
#if defined(ESP8266)
	bool isHidden;
	uint8_t unused[3];
#endif
};

struct struct_wifiInfo *wifiInfo;
uint8_t count_wifiInfo;

IPAddress addr_static_ip;
IPAddress addr_static_subnet;
IPAddress addr_static_gateway;
IPAddress addr_static_dns;

#define msSince(timestamp_before) (act_milli - (timestamp_before))

const char data_first_part[] PROGMEM = "{\"software_version\": \"" SOFTWARE_VERSION_STR "\", \"sensordatavalues\":[";
const char JSON_SENSOR_DATA_VALUES[] PROGMEM = "sensordatavalues";

/*****************************************************************
 * display values                                                *
 *****************************************************************/
static void display_debug(const String &text1, const String &text2)
{
	debug_outln_info(F("output debug text to displays..."));
	if (oled_ssd1306)
	{
		oled_ssd1306->clear();
		oled_ssd1306->displayOn();
		oled_ssd1306->setTextAlignment(TEXT_ALIGN_LEFT);
		oled_ssd1306->drawString(0, 12, text1);
		oled_ssd1306->drawString(0, 24, text2);
		oled_ssd1306->display();
	}
	if (oled_sh1106)
	{
		oled_sh1106->clear();
		oled_sh1106->displayOn();
		oled_sh1106->setTextAlignment(TEXT_ALIGN_LEFT);
		oled_sh1106->drawString(0, 12, text1);
		oled_sh1106->drawString(0, 24, text2);
		oled_sh1106->display();
	}
	if (lcd_1602)
	{
		lcd_1602->clear();
		lcd_1602->setCursor(0, 0);
		lcd_1602->print(text1);
		lcd_1602->setCursor(0, 1);
		lcd_1602->print(text2);
	}
	if (lcd_2004)
	{
		lcd_2004->clear();
		lcd_2004->setCursor(0, 0);
		lcd_2004->print(text1);
		lcd_2004->setCursor(0, 1);
		lcd_2004->print(text2);
	}
}

/*****************************************************************
 * read SDS011 sensor serial and firmware date                   *
 *****************************************************************/
static String SDS_version_date()
{

	if (cfg::sds_read && !last_value_SDS_version.length())
	{
		debug_outln_verbose(FPSTR(DBG_TXT_START_READING), FPSTR(DBG_TXT_SDS011_VERSION_DATE));
		is_SDS_running = SDS_cmd(PmSensorCmd::Start);
		delay(250);
#if defined(ESP8266)
		serialSDS.perform_work();
#endif
		serialSDS.flush();
		// Query Version/Date
		SDS_rawcmd(0x07, 0x00, 0x00);
		delay(400);
		const constexpr uint8_t header_cmd_response[2] = {0xAA, 0xC5};
		while (serialSDS.find(header_cmd_response, sizeof(header_cmd_response)))
		{
			uint8_t data[8];
			unsigned r = serialSDS.readBytes(data, sizeof(data));
			if (r == sizeof(data) && data[0] == 0x07 && SDS_checksum_valid(data))
			{
				char tmp[20];
				snprintf_P(tmp, sizeof(tmp), PSTR("%02d-%02d-%02d(%02x%02x)"),
						   data[1], data[2], data[3], data[4], data[5]);
				last_value_SDS_version = tmp;
				break;
			}
		}
		debug_outln_verbose(FPSTR(DBG_TXT_END_READING), FPSTR(DBG_TXT_SDS011_VERSION_DATE));
	}

	return last_value_SDS_version;
}

/*****************************************************************
 * read Next PM sensor serial and firmware date                   *
 *****************************************************************/

static uint8_t NPM_get_state()
{
	uint8_t result = 0;
	NPM_waiting_for_4 = NPM_REPLY_HEADER_4;
	debug_outln_info(F("State NPM..."));
	NPM_cmd(PmSensorCmd2::State);

	while (!serialNPM.available())
	{
		debug_outln("Wait for Serial...", DEBUG_MAX_INFO);
	}

	while (serialNPM.available() >= NPM_waiting_for_4)
	{
		const uint8_t constexpr header[2] = {0x81, 0x16};
		uint8_t state[1];
		uint8_t checksum[1];
		uint8_t test[4];

		switch (NPM_waiting_for_4)
		{
		case NPM_REPLY_HEADER_4:
			if (serialNPM.find(header, sizeof(header)))
				NPM_waiting_for_4 = NPM_REPLY_STATE_4;
			break;
		case NPM_REPLY_STATE_4:
			serialNPM.readBytes(state, sizeof(state));
			NPM_state(state[0]);
			result = state[0];
			NPM_waiting_for_4 = NPM_REPLY_CHECKSUM_4;
			break;
		case NPM_REPLY_CHECKSUM_4:
			serialNPM.readBytes(checksum, sizeof(checksum));
			memcpy(test, header, sizeof(header));
			memcpy(&test[sizeof(header)], state, sizeof(state));
			memcpy(&test[sizeof(header) + sizeof(state)], checksum, sizeof(checksum));
			NPM_data_reader(test, 4);
			NPM_waiting_for_4 = NPM_REPLY_HEADER_4;
			if (NPM_checksum_valid_4(test))
			{
				debug_outln_info(F("Checksum OK..."));
			}
			break;
		}
	}
	return result;
}

static bool NPM_start_stop()
{
	bool result = false;
	NPM_waiting_for_4 = NPM_REPLY_HEADER_4;
	debug_outln_info(F("Switch start/stop NPM..."));
	NPM_cmd(PmSensorCmd2::Change);

	while (!serialNPM.available())
	{
		debug_outln("Wait for Serial...", DEBUG_MAX_INFO);
	}

	while (serialNPM.available() >= NPM_waiting_for_4)
	{
		const uint8_t constexpr header[2] = {0x81, 0x15};
		uint8_t state[1];
		uint8_t checksum[1];
		uint8_t test[4];

		switch (NPM_waiting_for_4)
		{
		case NPM_REPLY_HEADER_4:
			if (serialNPM.find(header, sizeof(header)))
				NPM_waiting_for_4 = NPM_REPLY_STATE_4;
			break;
		case NPM_REPLY_STATE_4:
			serialNPM.readBytes(state, sizeof(state));
			NPM_state(state[0]);

			if (bitRead(state[0], 0) == 0)
			{
				debug_outln_info(F("NPM start..."));
				result = true;
			}
			else if (bitRead(state[0], 0) == 1)
			{
				debug_outln_info(F("NPM stop..."));
				result = false;
			}
			else
			{
				result = !is_NPM_running; //DANGER BECAUSE NON INITIALISED
			}
			NPM_waiting_for_4 = NPM_REPLY_CHECKSUM_4;
			break;
		case NPM_REPLY_CHECKSUM_4:
			serialNPM.readBytes(checksum, sizeof(checksum));
			memcpy(test, header, sizeof(header));
			memcpy(&test[sizeof(header)], state, sizeof(state));
			memcpy(&test[sizeof(header) + sizeof(state)], checksum, sizeof(checksum));
			NPM_data_reader(test, 4);
			NPM_waiting_for_4 = NPM_REPLY_HEADER_4;
			if (NPM_checksum_valid_4(test))
			{
				debug_outln_info(F("Checksum OK..."));
			}
			break;
		}
	}
	return result; //ATTENTION
}

static String NPM_version_date()
{
	//debug_outln_verbose(FPSTR(DBG_TXT_START_READING), FPSTR(DBG_TXT_NPM_VERSION_DATE));
	delay(250);
	NPM_waiting_for_6 = NPM_REPLY_HEADER_6;
	debug_outln_info(F("Version NPM..."));
	NPM_cmd(PmSensorCmd2::Version);

	while (!serialNPM.available())
	{
		debug_outln("Wait for Serial...", DEBUG_MAX_INFO);
	}

	while (serialNPM.available() >= NPM_waiting_for_6)
	{
		const uint8_t constexpr header[2] = {0x81, 0x17};
		uint8_t state[1];
		uint8_t data[2];
		uint8_t checksum[1];
		uint8_t test[6];

		switch (NPM_waiting_for_6)
		{
		case NPM_REPLY_HEADER_6:
			if (serialNPM.find(header, sizeof(header)))
				NPM_waiting_for_6 = NPM_REPLY_STATE_6;
			break;
		case NPM_REPLY_STATE_6:
			serialNPM.readBytes(state, sizeof(state));
			NPM_state(state[0]);
			NPM_waiting_for_6 = NPM_REPLY_DATA_6;
			break;
		case NPM_REPLY_DATA_6:
			if (serialNPM.readBytes(data, sizeof(data)) == sizeof(data))
			{
				NPM_data_reader(data, 2);
				uint16_t NPMversion = word(data[0], data[1]);
				last_value_NPM_version = String(NPMversion);
				//debug_outln_verbose(FPSTR(DBG_TXT_END_READING), FPSTR(DBG_TXT_NPM_VERSION_DATE));
				debug_outln_info(F("Next PM Firmware: "), last_value_NPM_version);
			}
			NPM_waiting_for_6 = NPM_REPLY_CHECKSUM_6;
			break;
		case NPM_REPLY_CHECKSUM_6:
			serialNPM.readBytes(checksum, sizeof(checksum));
			memcpy(test, header, sizeof(header));
			memcpy(&test[sizeof(header)], state, sizeof(state));
			memcpy(&test[sizeof(header) + sizeof(state)], data, sizeof(data));
			memcpy(&test[sizeof(header) + sizeof(state) + sizeof(data)], checksum, sizeof(checksum));
			NPM_data_reader(test, 6);
			NPM_waiting_for_6 = NPM_REPLY_HEADER_6;
			if (NPM_checksum_valid_6(test))
			{
				debug_outln_info(F("Checksum OK..."));
			}
			break;
		}
	}
	return last_value_NPM_version;
}


static String NPM_temp_humi() 
{
	uint16_t NPM_temp = 0;
	uint16_t NPM_humi = 0;
	NPM_waiting_for_8 = NPM_REPLY_HEADER_8;
	debug_outln_info(F("Temperature/Humidity in Next PM..."));
	NPM_cmd(PmSensorCmd2::Temphumi);
			while (!serialNPM.available())
			{
				debug_outln("Wait for Serial...", DEBUG_MAX_INFO);
			}

			while (serialNPM.available() >= NPM_waiting_for_8)
			{
				const uint8_t constexpr header[2] = {0x81, 0x14};
				uint8_t state[1];
				uint8_t data[4];
				uint8_t checksum[1];
				uint8_t test[8];

				switch (NPM_waiting_for_8)
				{
				case NPM_REPLY_HEADER_8:
					if (serialNPM.find(header, sizeof(header)))
						NPM_waiting_for_8 = NPM_REPLY_STATE_8;
					break;
				case NPM_REPLY_STATE_8:
					serialNPM.readBytes(state, sizeof(state));
					NPM_state(state[0]);
					NPM_waiting_for_8 = NPM_REPLY_BODY_8;
					break;
				case NPM_REPLY_BODY_8:
					if (serialNPM.readBytes(data, sizeof(data)) == sizeof(data))
					{
						NPM_data_reader(data, 4);
						 NPM_temp = word(data[0], data[1]);
						 NPM_humi = word(data[2], data[3]);
						debug_outln_verbose(F("Temperature (°C): "), String(NPM_temp / 100.0f));
						debug_outln_verbose(F("Relative humidity (%): "), String(NPM_humi / 100.0f));
					}
					NPM_waiting_for_8 = NPM_REPLY_CHECKSUM_8;
					break;
				case NPM_REPLY_CHECKSUM_16:
					serialNPM.readBytes(checksum, sizeof(checksum));
					memcpy(test, header, sizeof(header));
					memcpy(&test[sizeof(header)], state, sizeof(state));
					memcpy(&test[sizeof(header) + sizeof(state)], data, sizeof(data));
					memcpy(&test[sizeof(header) + sizeof(state) + sizeof(data)], checksum, sizeof(checksum));
					NPM_data_reader(test, 8);
					if (NPM_checksum_valid_8(test))
						debug_outln_info(F("Checksum OK..."));
					NPM_waiting_for_8 = NPM_REPLY_HEADER_8;
					break;
				}
			}
			return String(NPM_temp / 100.0f) + " / "+ String(NPM_humi / 100.0f);
}


/*****************************************************************
 * read IPS-7100 sensor serial and firmware date                   *
*****************************************************************/

static String IPS_version_date()
{
	debug_outln_info(F("Version IPS..."));
	String serial_data;

	IPS_cmd(PmSensorCmd3::Reset);

	if (serialIPS.available() > 0)
	{
	serial_data = serialIPS.readString();
	//Debug.println(serial_data);
	}

	int index1 = serial_data.indexOf("VERSION_NUMBER ");
	int index2 = serial_data.indexOf("\nSERIAL_NUMBER ");
	int index3 = serial_data.indexOf("\nD:");

	String version_ips = serial_data.substring(index1+15,index2-1);
	String serial_ips = serial_data.substring(index2+15,index3-1);

	last_value_IPS_version = version_ips + "/" + serial_ips;

	debug_outln_info(F("IPS-7100 Version/Serial Number: "), last_value_IPS_version);

	return last_value_IPS_version;
}

/*****************************************************************
 * disable unneeded NMEA sentences, TinyGPS++ needs GGA, RMC     *
 *****************************************************************/
static void disable_unneeded_nmea()
{
	serialGPS->println(F("$PUBX,40,GLL,0,0,0,0*5C")); // Geographic position, latitude / longitude
													  //	serialGPS->println(F("$PUBX,40,GGA,0,0,0,0*5A"));       // Global Positioning System Fix Data
	serialGPS->println(F("$PUBX,40,GSA,0,0,0,0*4E")); // GPS DOP and active satellites
													  //	serialGPS->println(F("$PUBX,40,RMC,0,0,0,0*47"));       // Recommended minimum specific GPS/Transit data
	serialGPS->println(F("$PUBX,40,GSV,0,0,0,0*59")); // GNSS satellites in view
	serialGPS->println(F("$PUBX,40,VTG,0,0,0,0*5E")); // Track made good and ground speed
}

/*****************************************************************
 * read config from spiffs                                       *
 *****************************************************************/

/* backward compatibility for the times when we stored booleans as strings */
static bool boolFromJSON(const DynamicJsonDocument &json, const __FlashStringHelper *key)
{
	if (json[key].is<const char *>())
	{
		return !strcmp_P(json[key].as<const char *>(), PSTR("true"));
	}
	return json[key].as<bool>();
}

static void readConfig(bool oldconfig = false)
{
	bool rewriteConfig = false;

	String cfgName(F("/config.json"));
	if (oldconfig)
	{
		cfgName += F(".old");
	}

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"
	File configFile = SPIFFS.open(cfgName, "r");
	if (!configFile)
	{
		if (!oldconfig)
		{
			return readConfig(true /* oldconfig */);
		}

		debug_outln_error(F("failed to open config file."));
		return;
	}

	debug_outln_info(F("opened config file..."));
	DynamicJsonDocument json(CONFIG_JSON_BUFFER_SIZE);
	DeserializationError err = deserializeJson(json, configFile.readString());
	debug_outln_info(F("parsing json: "), err.f_str());
	configFile.close();
#pragma GCC diagnostic pop

	// [KONFIG-KRITISCH] Bei unlesbarer Datei auf die Sicherungskopie zurueckgreifen.
	// Bisher wurde ein Parse-Fehler nur protokolliert und sonst ignoriert - saemtliche
	// Einstellungen fielen damit kommentarlos auf die Compile-Vorgaben zurueck, obwohl
	// writeConfig() vor jedem Schreiben eine intakte config.json.old anlegt.
	if (err && !oldconfig)
	{
		debug_outln_error(F("config.json nicht lesbar, weiche auf config.json.old aus"));
		readConfig(true /* oldconfig */);
		return;
	}
	if (err)
	{
		debug_outln_error(F("auch config.json.old nicht lesbar - es gelten die Vorgabewerte"));
	}

	if (!err)
	{
		// Gemessen am eingelesenen Dokument. Der Wert weicht um einige Byte von dem ab,
		// den writeConfig() meldet, weil dort die Schluessel aus dem Programmspeicher
		// kommen statt aus der Datei. Fuer die Warnschwelle zaehlt der Wert aus
		// writeConfig(), denn nur dort kann der Puffer ueberlaufen.
		config_json_used = json.memoryUsage();
		for (unsigned e = 0; e < sizeof(configShape) / sizeof(configShape[0]); ++e)
		{
			ConfigShapeEntry c;
			memcpy_P(&c, &configShape[e], sizeof(ConfigShapeEntry));
			if (json[c.cfg_key()].isNull())
			{
				continue;
			}
			switch (c.cfg_type)
			{
			case Config_Type_Bool:
				*(c.cfg_val.as_bool) = boolFromJSON(json, c.cfg_key());
				break;
			case Config_Type_UInt:
			case Config_Type_Time:
				*(c.cfg_val.as_uint) = json[c.cfg_key()].as<unsigned int>();
				break;
			case Config_Type_String:
			case Config_Type_Password:
				strncpy(c.cfg_val.as_str, json[c.cfg_key()].as<const char *>(), c.cfg_len);
				c.cfg_val.as_str[c.cfg_len] = '\0';
				break;
			};
		}

		// if (cfg::debug > DEBUG_MIN_INFO)
		// {
		// 	serializeJsonPretty(json, Debug); Debug.print('\n');
		// }

		// if (cfg::debug >= DEBUG_MIN_INFO)
		// {
		// 	serializeJsonPretty(json, Debug);
		// 	Debug.print('\n');
		// }

		String writtenVersion(json["SOFTWARE_VERSION"].as<const char *>());
		if (writtenVersion.length() && writtenVersion[0] == 'N' && SOFTWARE_VERSION != writtenVersion)
		{
			debug_outln_info(F("Rewriting old config from: "), writtenVersion);
			// would like to do that, but this would wipe firmware.old which the two stage loader
			// might still need
			// SPIFFS.format();
			rewriteConfig = true;
		}
		if (cfg::sending_intervall_ms < READINGTIME_SDS_MS)
		{
			cfg::sending_intervall_ms = READINGTIME_SDS_MS;
		}
		if (strcmp_P(cfg::senseboxid, PSTR("00112233445566778899aabb")) == 0)
		{
			cfg::senseboxid[0] = '\0';
			cfg::send2sensemap = false;
			rewriteConfig = true;
		}
		if (strlen(cfg::measurement_name_influx) == 0)
		{
			strcpy_P(cfg::measurement_name_influx, MEASUREMENT_NAME_INFLUX);
			rewriteConfig = true;
		}
		if (strcmp_P(cfg::host_influx, PSTR("api.luftdaten.info")) == 0)
		{
			cfg::host_influx[0] = '\0';
			cfg::send2influx = false;
			rewriteConfig = true;
		}
		if (boolFromJSON(json, F("pm24_read")) || boolFromJSON(json, F("pms32_read")))
		{
			cfg::pms_read = true;
			rewriteConfig = true;
		}
		if (boolFromJSON(json, F("bmp280_read")) || boolFromJSON(json, F("bme280_read")))
		{
			cfg::bmx280_read = true;
			rewriteConfig = true;
		}

		if (strlen(cfg::fs_ssid) == 0)
		{
			snprintf_P(cfg::fs_ssid, LEN_FS_SSID, PSTR("%s%s"), SSID_BASENAME, esp_chipid.c_str());
			debug_outln_info(F("Setting default AP SSID to "), cfg::fs_ssid);
			rewriteConfig = true;
		}
	}
	else
	{
		debug_outln_error(F("failed to load json config"));

		if (!oldconfig)
		{
			return readConfig(true /* oldconfig */);
		}
	}

	if (rewriteConfig)
	{
		writeConfig();
	}
}

static void init_config()
{

	debug_outln_info(F("mounting FS..."));

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"

#if defined(ESP32)
	bool spiffs_begin_ok = SPIFFS.begin(FORMAT_SPIFFS_IF_FAILED);
#else
	bool spiffs_begin_ok = SPIFFS.begin();
#endif

#pragma GCC diagnostic pop

	if (!spiffs_begin_ok)
	{
		debug_outln_error(F("failed to mount FS"));
		return;
	}
	readConfig();
}

/*****************************************************************
 * write config to spiffs                                        *
 *****************************************************************/
static bool writeConfig()
{
	DynamicJsonDocument json(CONFIG_JSON_BUFFER_SIZE);
	debug_outln_info(F("Saving config..."));
	json["SOFTWARE_VERSION"] = SOFTWARE_VERSION;

	for (unsigned e = 0; e < sizeof(configShape) / sizeof(configShape[0]); ++e)
	{
		ConfigShapeEntry c;
		memcpy_P(&c, &configShape[e], sizeof(ConfigShapeEntry));
		switch (c.cfg_type)
		{
		case Config_Type_Bool:
			json[c.cfg_key()].set(*c.cfg_val.as_bool);
			break;
		case Config_Type_UInt:
		case Config_Type_Time:
			json[c.cfg_key()].set(*c.cfg_val.as_uint);
			break;
		case Config_Type_Password:
		case Config_Type_String:
			json[c.cfg_key()].set(c.cfg_val.as_str);
			break;
		};
		yield(); // NEU: verhindert WDT reset
	}

	// [KONFIG-KRITISCH] Niemals eine unvollstaendige Konfiguration schreiben.
	// Laeuft das Dokument ueber, verwirft ArduinoJson die zuletzt eingefuegten
	// Schluessel ohne Fehlermeldung. Das Ergebnis waere gueltiges JSON mit
	// fehlenden Eintraegen - beim naechsten Start gaelten dort die Vorgabewerte.
	if (json.overflowed())
	{
		debug_outln_error(F("Konfiguration passt nicht in den Puffer - nicht gespeichert!"));
		debug_outln_error(F("CONFIG_JSON_BUFFER_SIZE muss erhöht werden."));
		return false;
	}

	// Fruehwarnung, lange bevor es eng wird.
	// Massgeblich ist die Belegung des Dokumentenpools, nicht die serialisierte
	// Dateigroesse: Jeder Eintrag kostet einen Slot plus den kopierten Schluesselnamen,
	// zusammen deutlich mehr als seine Darstellung in der Datei. Der Ueberlauf
	// richtet sich allein nach diesem Wert.
	config_json_used = json.memoryUsage();
	debug_outln_info(F("Konfigurationspuffer belegt (Byte): "), String(config_json_used));
	if (config_json_used * 10 > CONFIG_JSON_BUFFER_SIZE * 8)
	{
		debug_outln_error(F("WARNUNG: config.json belegt über 80 % des Puffers."));
		debug_outln_error(F("Vor weiteren Konfigurationsschlüsseln den Puffer vergrößern."));
	}

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"

	SPIFFS.remove(F("/config.json.old"));
	SPIFFS.rename(F("/config.json"), F("/config.json.old"));

	File configFile = SPIFFS.open(F("/config.json"), "w");
	if (configFile)
	{
		serializeJson(json, configFile);
		configFile.close();
		debug_outln_info(F("Config written successfully."));
	}
	else
	{
		debug_outln_error(F("failed to open config file for writing"));
		return false;
	}

#pragma GCC diagnostic pop

	return true;
}

/*****************************************************************
 * Prepare information for data Loggers                          *
 *****************************************************************/
static void createLoggerConfigs()
{
#if defined(ESP8266)
	auto new_session = []()
	{ return new BearSSL::Session; };
#else
	auto new_session = []()
	{ return nullptr; };
#endif
	// Laeuft auch nach dem Speichern der Konfiguration, damit geaenderte Sendeziele ohne
	// Neustart wirken. Deshalb zuerst den bisherigen Stand freigeben; die Fehlerzaehler
	// bleiben erhalten. Gesendet wird in dieser Zeit nicht - Webserver und Senden laufen
	// beide in loop(), und jede Sendung legt ihren TLS-Client neu an.
	for (unsigned i = 0; i < LoggerCount; ++i)
	{
#if defined(ESP8266)
		delete loggerConfigs[i].session;
#endif
		loggerConfigs[i].session = nullptr;
		loggerConfigs[i].destport = 0;
	}
	if (cfg::send2dusti)
	{
		loggerConfigs[LoggerSensorCommunity].destport = 80;
		if (cfg::ssl_dusti)
		{
			loggerConfigs[LoggerSensorCommunity].destport = 443;
			loggerConfigs[LoggerSensorCommunity].session = new_session();
		}
	}
	loggerConfigs[LoggerMadavi].destport = PORT_MADAVI;
	if (cfg::send2madavi && cfg::ssl_madavi)
	{
		loggerConfigs[LoggerMadavi].destport = 443;
		loggerConfigs[LoggerMadavi].session = new_session();
	}
	loggerConfigs[LoggerSensemap].destport = PORT_SENSEMAP;
	loggerConfigs[LoggerSensemap].session = new_session();
	loggerConfigs[LoggerFSapp].destport = PORT_FSAPP;
	loggerConfigs[Loggeraircms].destport = PORT_AIRCMS;
	loggerConfigs[LoggerInflux].destport = cfg::port_influx;
	if (cfg::send2influx && cfg::ssl_influx)
	{
		loggerConfigs[LoggerInflux].session = new_session();
	}
	loggerConfigs[LoggerCustom].destport = cfg::port_custom;
	if (cfg::send2custom && (cfg::ssl_custom || (cfg::port_custom == 443)))
	{
		loggerConfigs[LoggerCustom].session = new_session();
	}
}

/*****************************************************************
 * dew point helper function                                     *
 *****************************************************************/
static float dew_point(const float temperature, const float humidity)
{
	float dew_temp;
	const float k2 = 17.62;
	const float k3 = 243.12;

	dew_temp = k3 * (((k2 * temperature) / (k3 + temperature)) + log(humidity / 100.0f)) / (((k2 * k3) / (k3 + temperature)) - log(humidity / 100.0f));

	return dew_temp;
}

/*****************************************************************
 * Aussenluftfeuchte aus BME280 und DHT22                        *
 *****************************************************************/
// Der DHT22 sitzt im beluefteten Ansaugkanal und misst dort die Temperatur der
// Aussenluft. Der BME280 sitzt daneben im Gehaeuse ausserhalb des Ansaugkanals.
// Die Gehaeuseluft tauscht sich innerhalb von Minuten mit der Aussenluft aus und
// hat denselben Wasserdampfgehalt, wird tagsueber aber waermer - der BME280 zeigt
// dann eine zu niedrige relative Feuchte.
//
// Belegt an 694 Stundenmitteln vom 20.09. bis 20.10.2026 (Geraet 192.168.178.25):
// Die zehn groessten Temperaturunterschiede liegen ausnahmslos zwischen 12 und 13
// Uhr, also bei Sonneneinstrahlung; das Maximum betraegt 6,31 K (16.10., 13 Uhr).
// Nennenswert ist der Unterschied allerdings selten: Nur 44 der 694 Stunden
// (6,3 %) liegen ueber 1 K. Dann faellt die Korrektur aber deutlich aus - bei
// 6,3 K werden aus 40 % rund 59 % relativer Feuchte.
//
// Die Feuchtemessung des DHT22 selbst wird nicht verwendet. Gegen den BME280
// gehalten liest sie im Mittel 9,9 Punkte zu hoch bei 30-40 % und nur noch 4,2
// Punkte bei 60-70 %; oberhalb von 70 % verschwindet der Unterschied. Dieser
// Vergleich taugt aber nur als Hinweis, nicht als Beweis: Bezugsgroesse ist der
// BME280, dem hier gerade eine zu niedrige Anzeige nachgewiesen wird, und die
// niedrigen Bereiche sind genau die warmen Mittagsstunden. Ein Teil der
// Abweichung geht also auf den Gehaeuseeffekt zurueck. Der Rechenweg unten
// braucht die DHT22-Feuchte ohnehin nicht - er nimmt von jedem Sensor das, was
// dieser zuverlaessig misst.
//
// Deshalb: Dampfdruck vom BME280, Temperatur vom DHT22, daraus die relative
// Feuchte der Aussenluft. Beide Temperaturen enthalten denselben eingestellten
// Korrekturwert (temp_correction), so wie sie auch gesendet werden.
//
// Umgerechnet wird nur, wenn beide Sensoren eingeschaltet sind und in dieser
// Periode gueltige Mittelwerte liefern. Sonst gilt der BME280-Wert unveraendert.
// Ohne BME280 mit Feuchtemessung gibt es keinen Wert.

// Groesster zulaessiger Temperaturunterschied zwischen den beiden Sensoren.
// Gemessen wurden bis 6,31 K im Stundenmittel; deutlich mehr deutet auf einen
// Fehler eines Sensors hin, dann wird nicht umgerechnet.
static constexpr float AUSSENFEUCHTE_MAX_DELTA_T = 10.0f;

// Saettigungsdampfdruck ueber Wasser in hPa (Magnus-Formel, dieselben Konstanten
// wie in dew_point()).
static float saettigungsdampfdruck(const float temperature)
{
	return 6.112f * expf(17.62f * temperature / (243.12f + temperature));
}

// Relative Feuchte der Aussenluft in %, -1 ohne gueltigen BME280-Feuchtewert.
// korrigiert sagt, ob umgerechnet wurde oder der BME280-Wert unveraendert gilt.
static float aussenfeuchte(bool &korrigiert)
{
	korrigiert = false;
	if (!cfg::bmx280_read || bmx280_init_failed || bmx280.sensorID() != BME280_SENSOR_ID ||
		avg_n_BMX280 == 0 || last_value_BME280_H < 0.0f)
	{
		return -1.0f;
	}
	const float rh_bme = last_value_BME280_H;
	if (!cfg::dht_read || avg_n_DHT == 0 ||
		last_value_DHT_T < -40.0f || last_value_DHT_T > 80.0f ||
		fabsf(last_value_BMX280_T - last_value_DHT_T) > AUSSENFEUCHTE_MAX_DELTA_T)
	{
		return rh_bme;
	}
	float rh = rh_bme * saettigungsdampfdruck(last_value_BMX280_T) / saettigungsdampfdruck(last_value_DHT_T);
	if (rh > 100.0f)
	{
		rh = 100.0f;
	}
	korrigiert = true;
	return rh;
}

// Stand der zuletzt abgeschlossenen Periode, nur fuer die Werteseite. Zu Beginn jeder
// Periode leeren reset_averages() und reset_soil_cycle() die laufenden Mittel. Bis zur
// ersten Messung der neuen Periode - einen Rundenabstand lang - stand auf der Seite
// deshalb nur "-" bzw. "noch keine Messung". Bis dahin zeigt sie nun diesen Stand
// weiter an, mit dem n, auf dem er beruht. Datensatz, Server und Pumpensteuerung lesen
// davon nichts, sie bleiben bei der laufenden Periode.
struct MittelStand
{
	uint8_t n;
	float einzel_T, einzel_P, einzel_H;
	float mittel_T, mittel_P, mittel_H;

	// Laufender Stand. Als Element der Struktur und nicht als freie Funktion: Beim
	// Umsetzen der .ino setzt PlatformIO die Prototypen freier Funktionen an den
	// Dateianfang, also vor diese Struktur, und der Rueckgabetyp waere dort unbekannt.
	static MittelStand laufend_bmx280()
	{
		return {avg_n_BMX280, single_BMX280_T, single_BMX280_P, single_BME280_H,
			last_value_BMX280_T, last_value_BMX280_P, last_value_BME280_H};
	}
	// Der DHT22 misst keinen Druck.
	static MittelStand laufend_dht22()
	{
		return {avg_n_DHT, single_DHT_T, -1.0f, single_DHT_H,
			last_value_DHT_T, -1.0f, last_value_DHT_H};
	}
};
MittelStand vorperiode_BMX280 = {0, -128.0f, -1.0f, -1.0f, -128.0f, -1.0f, -1.0f};
MittelStand vorperiode_DHT = {0, -128.0f, -1.0f, -1.0f, -128.0f, -1.0f, -1.0f};
float vorperiode_aussenfeuchte = -1.0f;
bool vorperiode_aussenfeuchte_korrigiert = false;
uint8_t vorzyklus_soil_pos[MAX_SOIL_SENSOR_COUNT] = {};
uint8_t vorzyklus_soil_gueltig[MAX_SOIL_SENSOR_COUNT] = {};
float vorzyklus_soil_mittel[MAX_SOIL_SENSOR_COUNT] = {};
float vorzyklus_soil_streuung[MAX_SOIL_SENSOR_COUNT] = {};

// Unmittelbar vor reset_averages() und reset_soil_cycle() aufzurufen. Endete eine
// Periode ohne gelungene Messung, wird n=0 festgehalten und die Seite zeigt wie bisher
// "-". Alte Werte bleiben also hoechstens eine Periode lang stehen.
static void vorperiode_merken()
{
	vorperiode_BMX280 = MittelStand::laufend_bmx280();
	vorperiode_DHT = MittelStand::laufend_dht22();
	vorperiode_aussenfeuchte = aussenfeuchte(vorperiode_aussenfeuchte_korrigiert);
	for (uint8_t i = 0; i < MAX_SOIL_SENSOR_COUNT; ++i)
	{
		vorzyklus_soil_pos[i] = soil_cycle_pos[i];
		vorzyklus_soil_gueltig[i] = soil_history_count[i];
		soil_history_stats(i, vorzyklus_soil_mittel[i], vorzyklus_soil_streuung[i]);
	}
}

/*****************************************************************
 * dew point helper function                                     *
 *****************************************************************/
static float pressure_at_sealevel(const float temperature, const float pressure)
{
	float pressure_at_sealevel;

	pressure_at_sealevel = pressure * pow(((temperature + 273.15f) / (temperature + 273.15f + (0.0065f * readCorrectionOffset(cfg::height_above_sealevel)))), -5.255f);

	return pressure_at_sealevel;
}

/*****************************************************************
 * html helper functions                                         *
 *****************************************************************/
static void start_html_page(String &page_content, const String &title)
{
	last_page_load = millis();

	RESERVE_STRING(s, LARGE_STR);
	s = FPSTR(WEB_PAGE_HEADER);
	s.replace("{t}", title);
	server.setContentLength(CONTENT_LENGTH_UNKNOWN);
	server.send(200, FPSTR(TXT_CONTENT_TYPE_TEXT_HTML), s);

	server.sendContent_P(WEB_PAGE_HEADER_HEAD);

	s = FPSTR(WEB_PAGE_HEADER_BODY);
	s.replace("{t}", title);
	if (title != " ")
	{
		s.replace("{n}", F("&raquo;"));
	}
	else
	{
		s.replace("{n}", emptyString);
	}
	s.replace("{id}", esp_chipid);
	s.replace("{macid}", esp_mac_id);
	s.replace("{mac}", WiFi.macAddress());
	page_content += s;
}

static void end_html_page(String &page_content)
{
	if (page_content.length())
	{
		server.sendContent(page_content);
	}
	server.sendContent_P(WEB_PAGE_FOOTER);
}

// Mouseover-Hilfe zu den Eingabefeldern der Konfigurationsseite. Die Bereiche
// entsprechen den Pruefungen beim Speichern in webserver_config_send_body_post().
// Textfelder ohne eigenen Eintrag nennen in add_form_input() ihre Hoechstlaenge.
// Keine Apostrophe: Der Text steht in einem title-Attribut mit einfachen Anfuehrungszeichen.
static String eingabe_hilfe(const ConfigShapeId cfgid)
{
	switch (cfgid)
	{
	case Config_debug:
		return F("Umfang des Protokolls: 0 = nichts, 1 = Fehler, 2 = Warnungen, 3 = wenig, 4 = mehr, 5 = alles");
	case Config_sending_intervall_ms:
		return F("Abstand zwischen zwei Sendungen in Sekunden, 5 bis 86400");
	case Config_averaging_count:
		return F("Zahl der Messungen, die je Sendeintervall gemittelt werden, 1 bis 20");
	case Config_time_for_wifi_config:
		return F("So viele Sekunden bleibt der Konfigurationsmodus nach dem letzten Seitenaufruf offen");
	case Config_pump_auto_max_minutes:
		return F("Höchste Laufzeit der Automatik je Stunde, 1 bis 60 Minuten");
	case Config_pump_auto_burst_minutes:
		return F("So lange läuft die Automatik höchstens am Stück, danach folgt die Sickerpause; 1 bis 60 Minuten");
	case Config_pump_auto_soak_minutes:
		return F("Pause nach einer Laufzeit am Stück, damit das Wasser einsickert; 0 bis 120 Minuten");
	case Config_pump_auto_max_minutes_24h:
		return F("Höchste Laufzeit der Automatik in 24 Stunden; 0 bis 1440 Minuten, 0 = unbegrenzt");
	case Config_pump_manual_max_minutes:
		return F("Der Handbetrieb endet nach dieser Zeit von selbst; 0 bis 240 Minuten, 0 = unbegrenzt");
	case Config_pump_dry_run_minutes:
		return F("Steigt die Bodenfeuchte in so vielen Minuten Pumpenlauf nicht an, wird die Pumpe gesperrt; 0 bis 240, 0 = keine Sperre");
	case Config_pump_effect_min_percent:
		return F("Steigt die Bodenfeuchte je Lauf um weniger, erscheint eine Warnung; 1 bis 50 Prozentpunkte");
	case Config_soil_dry_raw_value:
		return F("Rohwert des Sensors im trockenen Zustand, entspricht 0 %. Größere Rohwerte gelten als ungültig");
	case Config_soil_wet_raw_value:
		return F("Rohwert des Sensors in Wasser, entspricht 100 %. Kleinere Rohwerte gelten als ungültig");
	case Config_pump_manual:
	case Config_pump_2_manual:
		return F("0 = aus, 1 = an im Handbetrieb, 2 = Automatik nach Bodenfeuchte");
	case Config_soil_low_percentage:
	case Config_soil_zone_2_low_percentage:
		return F("Die Pumpe schaltet ein, wenn der trockenste gültige Sensor des Bereichs darunter liegt; 0 bis 100 %");
	case Config_soil_high_percentage:
	case Config_soil_zone_2_high_percentage:
		return F("Die Pumpe schaltet aus, wenn der trockenste gültige Sensor des Bereichs darüber liegt; 0 bis 100 %");
	case Config_temp_correction:
		return F("Wird zu jeder gemessenen Temperatur addiert, z. B. -1.5");
	case Config_dnms_correction:
		return F("Wird zum gemessenen Schallpegel addiert, z. B. -1.5");
	case Config_height_above_sealevel:
		return F("Höhe des Geräts über dem Meeresspiegel in Metern, für den Luftdruck auf Meereshöhe");
	case Config_static_ip:
		return F("Feste IP-Adresse des Geräts, z. B. 192.168.178.25");
	case Config_static_subnet:
		return F("Meist 255.255.255.0");
	case Config_static_gateway:
		return F("Adresse des Routers, z. B. 192.168.178.1");
	case Config_static_dns:
		return F("Adresse des DNS-Servers, meist der Router");
	case Config_fs_ssid:
		return F("Name des eigenen WLAN im Konfigurationsmodus, zugleich Name des Geräts im Netz");
	case Config_senseboxid:
		return F("ID der senseBox aus der openSenseMap, 24 Zeichen");
	case Config_sensemap_access_token:
		return F("Schlüssel der Station aus der openSenseMap. leer = unverändert, - = löschen");
	case Config_sensemap_id_sds_p1:
	case Config_sensemap_id_sds_p2:
	case Config_sensemap_id_temperature:
	case Config_sensemap_id_humidity:
	case Config_sensemap_id_bme280_temperature:
	case Config_sensemap_id_bme280_humidity:
	case Config_sensemap_id_bme280_pressure:
	case Config_sensemap_id_soil_humidity:
	case Config_sensemap_id_pump_state:
	case Config_sensemap_id_outdoor_humidity:
		return F("ID des Sensors in der openSenseMap, 24 Zeichen; leer = nicht senden");
	case Config_host_custom:
	case Config_host_influx:
		return F("Name oder IP-Adresse des Servers");
	case Config_url_custom:
		return F("Pfad auf dem Server, beginnt mit /");
	case Config_url_influx:
		return F("Pfad auf dem Server, z. B. /write?db=sensoren");
	case Config_port_custom:
	case Config_port_influx:
		return F("Port des Servers, 1 bis 65535");
	case Config_measurement_name_influx:
		return F("Name der Messreihe in der InfluxDB");
	default:
		return String();
	}
}

// Zulaessiger Bereich eines Zahlenfelds, wie ihn webserver_config_send_body_post()
// durchsetzt. Die Seite prueft damit vor dem Absenden und markiert ungueltige Felder.
static bool eingabe_bereich(const ConfigShapeId cfgid, long &min, long &max)
{
	switch (cfgid)
	{
	case Config_debug:
		min = 0;
		max = 5;
		return true;
	case Config_sending_intervall_ms:
		min = 5;
		max = 86400;
		return true;
	case Config_averaging_count:
		min = 1;
		max = AVERAGING_COUNT_MAX;
		return true;
	case Config_pump_auto_max_minutes:
	case Config_pump_auto_burst_minutes:
		min = 1;
		max = 60;
		return true;
	case Config_pump_auto_soak_minutes:
		min = 0;
		max = 120;
		return true;
	case Config_pump_auto_max_minutes_24h:
		min = 0;
		max = 1440;
		return true;
	case Config_pump_manual_max_minutes:
	case Config_pump_dry_run_minutes:
		min = 0;
		max = 240;
		return true;
	case Config_pump_effect_min_percent:
		min = 1;
		max = 50;
		return true;
	case Config_soil_dry_raw_value:
	case Config_soil_wet_raw_value:
		min = 1;
		max = 1024;
		return true;
	case Config_pump_manual:
	case Config_pump_2_manual:
		min = 0;
		max = 2;
		return true;
	case Config_soil_low_percentage:
	case Config_soil_high_percentage:
	case Config_soil_zone_2_low_percentage:
	case Config_soil_zone_2_high_percentage:
		min = 0;
		max = 100;
		return true;
	case Config_port_custom:
	case Config_port_influx:
		min = 1;
		max = 65535;
		return true;
	default:
		return false;
	}
}

static void add_form_input(String &page_content, const ConfigShapeId cfgid, const __FlashStringHelper *info, const int length)
{
	RESERVE_STRING(s, MED_STR);
	s = F("<tr>"
		  "<td{h}>{i}:&nbsp;</td>"
		  "<td style='width:{l}em'>"
		  "<input type='{t}' name='{n}' id='{n}'{b} placeholder='{i}' value='{v}' maxlength='{l}' style='width:{l}em;min-width:2.5em;box-sizing:border-box'/>"
		  "</td></tr>");
	String t_value;
	ConfigShapeEntry c;
	memcpy_P(&c, &configShape[cfgid], sizeof(ConfigShapeEntry));
	switch (c.cfg_type)
	{
	case Config_Type_UInt:
		t_value = String(*c.cfg_val.as_uint);
		s.replace("{t}", F("number"));
		break;
	case Config_Type_Time:
		t_value = String((*c.cfg_val.as_uint) / 1000);
		s.replace("{t}", F("number"));
		break;
	default:
		if (c.cfg_type == Config_Type_Password)
		{
			s.replace("{t}", F("password"));
			if (cfgid != Config_sensemap_access_token)
			{
				info = FPSTR(INTL_PASSWORD);
			}
		}
		else
		{
			t_value = c.cfg_val.as_str;
			t_value.replace("'", "&#39;");
			s.replace("{t}", F("text"));
		}
	}
	String hilfe = eingabe_hilfe(cfgid);
	if (!hilfe.length() && (c.cfg_type == Config_Type_String || c.cfg_type == Config_Type_Password))
	{
		hilfe = String(F("max. ")) + String(length) + F(" Zeichen");
	}
	s.replace("{h}", hilfe.length() ? String(F(" title='")) + hilfe + F("'") : String());
	long bereich_min, bereich_max;
	if (eingabe_bereich(cfgid, bereich_min, bereich_max))
	{
		const String bereich = String(F(" data-min='")) + String(bereich_min) + F("' data-max='") + String(bereich_max) +
			F("' min='") + String(bereich_min) + F("' max='") + String(bereich_max) + F("'");
		s.replace("{b}", bereich);
	}
	else if (cfgid == Config_sensemap_access_token)
	{
		// Sonst traegt der Browser hier ein gespeichertes Kennwort des Geraets ein.
		s.replace("{b}", F(" autocomplete='new-password'"));
	}
	else
	{
		s.replace("{b}", emptyString);
	}
	s.replace("{i}", info);
	s.replace("{n}", String(c.cfg_key()));
	s.replace("{v}", t_value);
	s.replace("{l}", String(length));
	page_content += s;
}

static String form_checkbox(const ConfigShapeId cfgid, const String &info, const bool linebreak)
{
	RESERVE_STRING(s, MED_STR);
	s = F("<label for='{n}'>"
		  "<input type='checkbox' name='{n}' value='1' id='{n}' {c}/>"
		  "<input type='hidden' name='{n}' value='0'/>"
		  "{i}</label><br/>");
	if (*configShape[cfgid].cfg_val.as_bool)
	{
		s.replace("{c}", F(" checked='checked'"));
	}
	else
	{
		s.replace("{c}", emptyString);
	};
	s.replace("{i}", info);
	s.replace("{n}", String(configShape[cfgid].cfg_key()));
	if (!linebreak)
	{
		s.replace("<br/>", emptyString);
	}
	return s;
}

static String form_select_lang()
{
	String s_select = F(" selected='selected'");
	String s = F("<tr>"
				 "<td>" INTL_LANGUAGE ":&nbsp;</td>"
				 "<td>"
				 "<select id='current_lang' name='current_lang'>"
				 "<option value='BG'>Bulgarian (BG)</option>"
				 "<option value='CN'>中文 (CN)</option>"
				 "<option value='CZ'>Český (CZ)</option>"
				 "<option value='DE'>Deutsch (DE)</option>"
				 "<option value='DK'>Dansk (DK)</option>"
				 "<option value='EE'>Eesti keel (EE)</option>"
				 "<option value='EN'>English (EN)</option>"
				 "<option value='ES'>Español (ES)</option>"
				 "<option value='FR'>Français (FR)</option>"
				 "<option value='GR'>Ελληνικά (GR)</option>"
				 "<option value='HR'>Hrvatski (HR)</option>"
				 "<option value='IT'>Italiano (IT)</option>"
				 "<option value='JP'>日本語 (JP)</option>"
				 "<option value='LT'>Lietuvių kalba (LT)</option>"
				 "<option value='LU'>Lëtzebuergesch (LU)</option>"
				 "<option value='LV'>Latviešu valoda (LV)</option>"
				 "<option value='NL'>Nederlands (NL)</option>"
				 "<option value='HU'>Magyar (HU)</option>"
				 "<option value='PL'>Polski (PL)</option>"
				 "<option value='PT'>Português (PT)</option>"
				 "<option value='BR'>Português brasileiro (BR)</option>"
				 "<option value='RO'>Română (RO)</option>"
				 "<option value='RS'>Srpski (RS)</option>"
				 "<option value='RU'>Русский (RU)</option>"
				 "<option value='SI'>Slovenščina (SI)</option>"
				 "<option value='SK'>Slovák (SK)</option>"
				 "<option value='FI'>Suomi (FI)</option>"
				 "<option value='SE'>Svenska (SE)</option>"
				 "<option value='TR'>Türkçe (TR)</option>"
				 "<option value='UA'>український (UA)</option>"
				 "</select>"
				 "</td>"
				 "</tr>");

	s.replace("'" + String(cfg::current_lang) + "'>", "'" + String(cfg::current_lang) + "'" + s_select + ">");
	return s;
}

static void add_warning_first_cycle(String &page_content)
{
	String s = FPSTR(INTL_TIME_TO_FIRST_MEASUREMENT);
	unsigned int time_to_first = cfg::sending_intervall_ms - msSince(starttime);
	if (time_to_first > cfg::sending_intervall_ms)
	{
		time_to_first = 0;
	}
	s.replace("{v}", String(((time_to_first + 500) / 1000)));
	page_content += s;
}

static void add_age_last_values(String &s)
{
	s += "<b>";
	unsigned int time_since_last = msSince(starttime);
	if (time_since_last > cfg::sending_intervall_ms)
	{
		time_since_last = 0;
	}
	s += String((time_since_last + 500) / 1000);
	s += FPSTR(INTL_TIME_SINCE_LAST_MEASUREMENT);
	s += FPSTR(WEB_B_BR_BR);
}

/*****************************************************************
 * Webserver request auth: prompt for BasicAuth
 *
 * -Provide BasicAuth for all page contexts except /values and images
 *****************************************************************/
static bool webserver_request_auth()
{
	if (cfg::www_basicauth_enabled && !wificonfig_loop)
	{
		debug_outln_info(F("validate request auth..."));
		if (!server.authenticate(cfg::www_username, cfg::www_password))
		{
			server.requestAuthentication(BASIC_AUTH, "Sensor Login", F("Authentication failed"));
			return false;
		}
	}
	return true;
}

static void sendHttpRedirect() {
	const IPAddress defaultIP(
		default_ip_first_octet, 
		default_ip_second_octet, 
		default_ip_third_octet, 
		default_ip_fourth_octet);

	//String defaultAddress = F("http://") + defaultIP.toString() + F("/config");
	String defaultAddress = F("http://192.168.4.1/config");
	server.sendHeader(F("Location"), defaultAddress);
	server.send(302, FPSTR(TXT_CONTENT_TYPE_TEXT_HTML), emptyString);
}

/*****************************************************************
 * Webserver root: show all options                              *
 *****************************************************************/
static void webserver_root()
{
	if (WiFi.status() != WL_CONNECTED)
	{
		sendHttpRedirect();
	}
	else
	{
		if (!webserver_request_auth())
		{
			return;
		}

		RESERVE_STRING(page_content, XLARGE_STR);
		start_html_page(page_content, emptyString);
		debug_outln_info(F("ws: root ..."));

		// Enable Pagination
		page_content += FPSTR(WEB_ROOT_PAGE_CONTENT);
		page_content.replace(F("{t}"), FPSTR(INTL_CURRENT_DATA));
		page_content.replace(F("{s}"), FPSTR(INTL_DEVICE_STATUS));
		page_content.replace(F("{conf}"), FPSTR(INTL_CONFIGURATION));
		page_content.replace(F("{restart}"), FPSTR(INTL_RESTART_SENSOR));
		page_content.replace(F("{debug}"), FPSTR(INTL_DEBUG_LEVEL));
		end_html_page(page_content);
	}
}

/*****************************************************************
 * Webserver config: show config page                            *
 *****************************************************************/
// Einstellungen, deren Aenderung ohne Neustart wirkt: Die Firmware liest sie bei jeder
// Verwendung frisch aus cfg, oder sie gelten ohnehin erst beim naechsten Anlass. Alle
// uebrigen wertet sie nur beim Start aus - WLAN, Hostname und feste IP, Sensoren und
// Displays (eingerichtet in setup()), das OTA-Passwort und das Energiesparen des WLAN.
// Die Sensoren gehoeren auch deshalb dazu, weil ein abgeschalteter Bodensensor die
// Pumpensteuerung anhielte, waehrend eine Pumpe womoeglich laeuft; der Neustart setzt
// die Relais sicher zurueck. Eine neue Einstellung gilt als neustartpflichtig, bis sie
// hier eingetragen ist.
static bool sofort_wirksam(const __FlashStringHelper *key)
{
	auto ist = [key](const char *k)
	{ return key == FPSTR(k); };
	return
		// Bewaesserung, gelesen in fetchSensorSoil() und bei den Pumpengrenzen
		ist(CFG_KEY_SOIL_DRY_RAW_VALUE) || ist(CFG_KEY_SOIL_WET_RAW_VALUE) ||
		ist(CFG_KEY_SOIL_LOW_PERCENTAGE) || ist(CFG_KEY_SOIL_HIGH_PERCENTAGE) ||
		ist(CFG_KEY_SOIL_ZONE_1_SENSOR_COUNT) || ist(CFG_KEY_SOIL_ZONE_2_SENSOR_COUNT) ||
		ist(CFG_KEY_SOIL_ZONE_2_LOW_PERCENTAGE) || ist(CFG_KEY_SOIL_ZONE_2_HIGH_PERCENTAGE) ||
		ist(CFG_KEY_PUMP_MANUAL) || ist(CFG_KEY_PUMP_2_MANUAL) ||
		ist(CFG_KEY_PUMP_AUTO_MAX_MINUTES) || ist(CFG_KEY_PUMP_AUTO_BURST_MINUTES) ||
		ist(CFG_KEY_PUMP_AUTO_SOAK_MINUTES) || ist(CFG_KEY_PUMP_AUTO_MAX_MINUTES_24H) ||
		ist(CFG_KEY_PUMP_MANUAL_MAX_MINUTES) || ist(CFG_KEY_PUMP_DRY_RUN_MINUTES) ||
		ist(CFG_KEY_PUMP_EFFECT_MIN_PERCENT) ||
		// Messung und Protokoll. Intervall und Mittelungszahl gelten ab sofort; die laufende
		// Periode kann einmal unregelmaessig ausfallen, ein Neustart wuerde mehr stoeren
		ist(CFG_KEY_SENDING_INTERVALL_MS) || ist(CFG_KEY_AVERAGING_COUNT) ||
		ist(CFG_KEY_TEMP_CORRECTION) || ist(CFG_KEY_DNMS_CORRECTION) ||
		ist(CFG_KEY_HEIGHT_ABOVE_SEALEVEL) || ist(CFG_KEY_DEBUG) ||
		// Weboberflaeche und Anzeigeinhalt, bei jeder Anfrage bzw. Anzeige gelesen
		ist(CFG_KEY_WWW_BASICAUTH_ENABLED) || ist(CFG_KEY_WWW_USERNAME) ||
		ist(CFG_KEY_WWW_PASSWORD) || ist(CFG_KEY_DISPLAY_WIFI_INFO) ||
		ist(CFG_KEY_DISPLAY_DEVICE_INFO) ||
		// Gelten erst beim naechsten Anlass: Konfigurationsmodus, Firmware-Update
		ist(CFG_KEY_FS_PWD) || ist(CFG_KEY_TIME_FOR_WIFI_CONFIG) || ist(CFG_KEY_CURRENT_LANG) ||
		ist(CFG_KEY_AUTO_UPDATE) || ist(CFG_KEY_USE_BETA) ||
		// Sendeziele. Ports und TLS richtet createLoggerConfigs() nach dem Speichern neu ein
		ist(CFG_KEY_SEND2DUSTI) || ist(CFG_KEY_SSL_DUSTI) || ist(CFG_KEY_SEND2MADAVI) ||
		ist(CFG_KEY_SSL_MADAVI) || ist(CFG_KEY_SEND2SENSEMAP) || ist(CFG_KEY_SEND2FSAPP) ||
		ist(CFG_KEY_SEND2AIRCMS) || ist(CFG_KEY_SEND2CSV) || ist(CFG_KEY_SENSEBOXID) ||
		ist(CFG_KEY_SENSEMAP_ACCESS_TOKEN) ||
		ist(CFG_KEY_SENSEMAP_ID_SDS_P1) || ist(CFG_KEY_SENSEMAP_ID_SDS_P2) ||
		ist(CFG_KEY_SENSEMAP_ID_TEMPERATURE) || ist(CFG_KEY_SENSEMAP_ID_HUMIDITY) ||
		ist(CFG_KEY_SENSEMAP_ID_BME280_TEMPERATURE) ||
		ist(CFG_KEY_SENSEMAP_ID_BME280_HUMIDITY) || ist(CFG_KEY_SENSEMAP_ID_BME280_PRESSURE) ||
		ist(CFG_KEY_SENSEMAP_ID_SOIL_HUMIDITY) || ist(CFG_KEY_SENSEMAP_ID_PUMP_STATE) ||
		ist(CFG_KEY_SENSEMAP_ID_OUTDOOR_HUMIDITY) || ist(CFG_KEY_SEND2CUSTOM) ||
		ist(CFG_KEY_HOST_CUSTOM) || ist(CFG_KEY_URL_CUSTOM) || ist(CFG_KEY_PORT_CUSTOM) ||
		ist(CFG_KEY_USER_CUSTOM) || ist(CFG_KEY_PWD_CUSTOM) || ist(CFG_KEY_SSL_CUSTOM) ||
		ist(CFG_KEY_SEND2INFLUX) || ist(CFG_KEY_HOST_INFLUX) || ist(CFG_KEY_URL_INFLUX) ||
		ist(CFG_KEY_PORT_INFLUX) || ist(CFG_KEY_USER_INFLUX) || ist(CFG_KEY_PWD_INFLUX) ||
		ist(CFG_KEY_MEASUREMENT_NAME_INFLUX) || ist(CFG_KEY_SSL_INFLUX);
}

// Pruefsumme (FNV-1a) ueber alle Einstellungen, die erst nach einem Neustart wirken.
// Vor und nach dem Uebernehmen gebildet, entscheidet ihr Vergleich, ob neu gestartet
// werden muss. Der Browser schickt immer das ganze Formular; frueher loeste schon das
// blosse Vorhandensein eines solchen Feldes den Neustart aus, auch bei unveraendertem
// Wert - und mit ihm fiel ein eingeschaltetes Relais kurz ab.
static uint32_t neustart_pruefsumme()
{
	uint32_t h = 2166136261UL;
	auto mische = [&h](const void *daten, const size_t laenge)
	{
		const uint8_t *p = static_cast<const uint8_t *>(daten);
		for (size_t i = 0; i < laenge; ++i)
		{
			h ^= p[i];
			h *= 16777619UL;
		}
	};
	for (unsigned e = 0; e < sizeof(configShape) / sizeof(configShape[0]); ++e)
	{
		ConfigShapeEntry c;
		memcpy_P(&c, &configShape[e], sizeof(ConfigShapeEntry));
		if (sofort_wirksam(c.cfg_key()))
		{
			continue;
		}
		switch (c.cfg_type)
		{
		case Config_Type_Bool:
			mische(c.cfg_val.as_bool, sizeof(bool));
			break;
		case Config_Type_UInt:
		case Config_Type_Time:
			mische(c.cfg_val.as_uint, sizeof(unsigned int));
			break;
		case Config_Type_String:
		case Config_Type_Password:
			// Mit abschliessender Null, sonst waeren "ab"+"c" und "a"+"bc" gleich.
			mische(c.cfg_val.as_str, strlen(c.cfg_val.as_str) + 1);
			break;
		}
	}
	return h;
}

// Ein Sensor erscheint auf der Konfigurationsseite nur, wenn er unter "Sensoren"
// gewaehlt ist. Zeilen, die zu bestimmten Sensoren gehoeren, tragen deshalb deren
// Schluessel in data-sensor (mehrere durch Leerzeichen, einer genuegt); sensoren() im
// Skript der Seite blendet sie beim Setzen oder Entfernen eines Hakens sofort ein oder
// aus. Ausgeblendete Felder bleiben im Formular, ihre Werte also erhalten.
static void nur_mit_sensor(String &zeilen, const __FlashStringHelper *schluessel, const bool sichtbar)
{
	String tr(F("<tr data-sensor='"));
	tr += schluessel;
	tr += sichtbar ? F("'>") : F("' style='display:none'>");
	zeilen.replace(F("<tr>"), tr);
}

// Sendet den bisher gesammelten Teil der Seite und leert ihn. Grosse feste Teile -
// Skripte und Stilangaben - gehen danach mit server.sendContent_P() direkt aus dem
// Flash hinaus, in kleinen Portionen und ohne Kopie in den RAM. Sonst muesste der Heap
// sie am Stueck aufnehmen: gemessen bis 8,5 KB in einem String, mit dem Pruef-Skript
// rund 12 KB, bei etwa 20 KB groesstem freien Block. Ein leerer String darf nicht
// gesendet werden, denn im Chunked-Modus beendet ein leeres Stueck die ganze Antwort.
static void seite_senden(String &page_content)
{
	if (page_content.length())
	{
		server.sendContent(page_content);
		page_content = emptyString;
	}
}

static void webserver_config_send_body_get(String &page_content)
{
	auto add_form_checkbox = [&page_content](const ConfigShapeId cfgid, const String &info)
	{
		page_content += form_checkbox(cfgid, info, true);
	};

	auto add_form_checkbox_sensor = [&add_form_checkbox](const ConfigShapeId cfgid, __const __FlashStringHelper *info)
	{
		add_form_checkbox(cfgid, add_sensor_type(info));
	};

	server.sendContent(page_content);
	page_content = emptyString;
	yield();
	server.sendContent(F("<form method='POST' action='/config' style='width:100%;' novalidate>\n"));
	// Der Reiter "Bodenfeuchte" (r5) steht vorn und ist beim Oeffnen gewaehlt - ausser im
	// Konfigurationsmodus, dort geht es zuerst um die WLAN-Daten, und ohne Bodensensor,
	// dann ist der Reiter ausgeblendet.
	server.sendContent((wificonfig_loop || !cfg::soil_read)
		? F("<input class='radio' id='r5' name='group' type='radio'>"
			"<input class='radio' id='r1' name='group' type='radio' checked>")
		: F("<input class='radio' id='r5' name='group' type='radio' checked>"
			"<input class='radio' id='r1' name='group' type='radio'>"));
	server.sendContent(F("<input class='radio' id='r2' name='group' type='radio'>"
					  "<input class='radio' id='r3' name='group' type='radio'>"
					  "<input class='radio' id='r4' name='group' type='radio'>"));
	yield();
	server.sendContent(cfg::soil_read
		? F("<div class='tabs'><label class='tab' id='tab5' for='r5' data-sensor='soil_read'>Bodenfeuchte</label>")
		: F("<div class='tabs'><label class='tab' id='tab5' for='r5' data-sensor='soil_read' style='display:none'>Bodenfeuchte</label>"));
	server.sendContent(F(""
					  "<label class='tab' id='tab1' for='r1'>" INTL_WIFI_SETTINGS "</label>"
					  "<label class='tab' id='tab2' for='r2'>"));
	page_content += FPSTR(INTL_MORE_SETTINGS);
	page_content += F("</label>"
					  "<label class='tab' id='tab3' for='r3'>");
	page_content += FPSTR(INTL_SENSORS);
	page_content += F("</label>"
					  "<label class='tab' id='tab4' for='r4'>APIs"
					  "</label></div>");
	// Zwei Knoepfe. "Übernehmen" speichert und wendet an; die Eingabetaste loest ihn aus,
	// denn er ist der erste Knopf dieses Formulars. "Neu starten" gehoert zum leeren
	// Formular neustart_form am Seitenende: Er startet neu, ohne Eingaben mitzuschicken.
	// Die Meldung schwebt fest oben im sichtbaren Bereich und blendet sich aus, die
	// Rueckfrage zum Neustart erscheint als Dialog in der Fenstermitte - beides ohne die
	// Seite zu verschieben. Markierungen an den Feldern setzt das Skript am Seitenende.
	seite_senden(page_content);
	server.sendContent_P(PSTR("<style>"
					  "#meldung{position:fixed;top:calc(env(safe-area-inset-top,0px) + 12px);left:50%;transform:translateX(-50%);"
					  "max-width:90%;z-index:30;padding:2px 16px;border-radius:5px;color:#fff;background:#2a9;"
					  "box-shadow:0 2px 8px rgba(0,0,0,.3);opacity:0;transition:opacity .4s;pointer-events:none}"
					  "#meldung p{margin:6px 0}"
					  "input.fehl{outline:2px solid #b33;outline-offset:1px}"
					  "input.korr{outline:2px solid #d80;outline-offset:1px}"
					  ".feldhinweis{display:block;font-size:smaller;font-weight:normal}"
					  ".feldhinweis.fehl{color:#b33}.feldhinweis.korr{color:#b60}"
					  "#neustart_hinweis{position:fixed;top:0;left:0;right:0;bottom:0;background:rgba(0,0,0,.4);z-index:40;"
					  "align-items:center;justify-content:center}"
					  "#neustart_hinweis:not([hidden]){display:flex}"
					  "#neustart_hinweis>div{background:#fff;color:#000;border-radius:5px;padding:16px;width:24em;max-width:90%;"
					  "box-shadow:0 4px 16px rgba(0,0,0,.4)}"
					  "</style>"
					  "<div id='meldung'></div>"
					  "<p style='display:flex;gap:8px'>"
					  "<input type='submit' value='Übernehmen' style='flex:1;width:auto;background:#2a9'/>"
					  "<input type='submit' form='neustart_form' value='Neu starten' style='flex:1;width:auto'/></p>"
					  "<div id='neustart_hinweis' hidden><div>"
					  "<p style='margin-top:0'>Es ist ein Neustart nötig, um die Änderungen durchzuführen.</p>"
					  "<p style='display:flex;gap:8px;margin:0'>"
					  "<input type='button' id='neustart_ok' value='OK' style='flex:1;color:#fff;background:#b33;border:none;border-radius:5px;padding:9px;font-size:medium;cursor:pointer'/>"
					  "<input type='button' id='neustart_abbruch' value='Abbruch' style='flex:1;color:#fff;background:#777;border:none;border-radius:5px;padding:9px;font-size:medium;cursor:pointer'/>"
					  "</p></div></div>"));
	page_content += F("<div class='panels'>"
					  "<div class='panel' id='panel1'>");

	server.sendContent(page_content);
	page_content = emptyString;

	if (wificonfig_loop)
	{ // scan for wlan ssids
		page_content += F("<div id='wifilist'>" INTL_WIFI_NETWORKS "</div><br/>");
	}
	page_content += FPSTR(TABLE_TAG_OPEN);
	add_form_input(page_content, Config_wlanssid, FPSTR(INTL_FS_WIFI_NAME), LEN_WLANSSID - 1);
	add_form_input(page_content, Config_wlanpwd, FPSTR(INTL_PASSWORD), LEN_CFG_PASSWORD - 1);
	page_content += FPSTR(TABLE_TAG_CLOSE_BR);

	server.sendContent(page_content);
	page_content = emptyString;

	page_content += F("<hr/>");

	page_content += FPSTR(WEB_BR_LF_B);
	page_content += FPSTR(INTL_AB_HIER_NUR_ANDERN);
	page_content += FPSTR(WEB_B_BR);
	page_content += FPSTR(BR_TAG);

	server.sendContent(page_content);
	page_content = emptyString;

	add_form_checkbox(Config_www_basicauth_enabled, FPSTR(INTL_BASICAUTH));
	page_content += FPSTR(TABLE_TAG_OPEN);
	add_form_input(page_content, Config_www_username, FPSTR(INTL_USER), LEN_WWW_USERNAME - 1);
	add_form_input(page_content, Config_www_password, FPSTR(INTL_PASSWORD), LEN_CFG_PASSWORD - 1);
	page_content += FPSTR(TABLE_TAG_CLOSE_BR);
	page_content += FPSTR(BR_TAG);

	server.sendContent(page_content);

	if (!wificonfig_loop)
	{
		page_content = FPSTR(INTL_FS_WIFI_DESCRIPTION);
		page_content += FPSTR(BR_TAG);

		page_content += FPSTR(TABLE_TAG_OPEN);
		add_form_input(page_content, Config_fs_ssid, FPSTR(INTL_FS_WIFI_NAME), LEN_FS_SSID - 1);
		add_form_input(page_content, Config_fs_pwd, FPSTR(INTL_PASSWORD), LEN_CFG_PASSWORD - 1);
		page_content += FPSTR(TABLE_TAG_CLOSE_BR);

		server.sendContent(page_content);
	}

	page_content = tmpl(FPSTR(WEB_DIV_PANEL), String(2));

	add_form_checkbox(Config_has_display, FPSTR(INTL_DISPLAY));
	add_form_checkbox(Config_has_sh1106, FPSTR(INTL_SH1106));
	add_form_checkbox(Config_has_flipped_display, FPSTR(INTL_FLIP_DISPLAY));
	add_form_checkbox(Config_has_lcd1602_27, FPSTR(INTL_LCD1602_27));
	add_form_checkbox(Config_has_lcd1602, FPSTR(INTL_LCD1602_3F));

	server.sendContent(page_content);
	page_content = emptyString;

	add_form_checkbox(Config_has_lcd2004_27, FPSTR(INTL_LCD2004_27));
	add_form_checkbox(Config_has_lcd2004, FPSTR(INTL_LCD2004_3F));
	add_form_checkbox(Config_display_wifi_info, FPSTR(INTL_DISPLAY_WIFI_INFO));
	add_form_checkbox(Config_display_device_info, FPSTR(INTL_DISPLAY_DEVICE_INFO));

	page_content += FPSTR(WEB_BR_LF_B);
	page_content += F(INTL_STATIC_IP_TEXT);
	page_content += FPSTR(WEB_B_BR);
	page_content += FPSTR(TABLE_TAG_OPEN);
	add_form_input(page_content, Config_static_ip, FPSTR(INTL_STATIC_IP), 15);
	add_form_input(page_content, Config_static_subnet, FPSTR(INTL_STATIC_SUBNET), 15);
	add_form_input(page_content, Config_static_gateway, FPSTR(INTL_STATIC_GATEWAY), 15);
	add_form_input(page_content, Config_static_dns, FPSTR(INTL_STATIC_DNS), 15);
	page_content += FPSTR(TABLE_TAG_CLOSE_BR);

	server.sendContent(page_content);
	page_content = FPSTR(WEB_BR_LF_B);
	page_content += F(INTL_FIRMWARE);
	page_content += FPSTR(WEB_B_BR);
	add_form_checkbox(Config_auto_update, FPSTR(INTL_AUTO_UPDATE));
	add_form_checkbox(Config_use_beta, FPSTR(INTL_USE_BETA));

	page_content += FPSTR(TABLE_TAG_OPEN);
	page_content += form_select_lang();
	add_form_input(page_content, Config_ota_password, F("Passwort für Firmware-Update per WLAN (leer = deaktiviert)"), LEN_CFG_PASSWORD - 1);
	page_content += FPSTR(TABLE_TAG_CLOSE_BR);

	server.sendContent(page_content);
	page_content = emptyString;

	page_content += F("<script>"
					  "var $ = function(e) { return document.getElementById(e); };"
					  "function updateOTAOptions() { "
					  "$('current_lang').disabled = $('use_beta').disabled = !$('auto_update').checked; "
					  "}; updateOTAOptions(); $('auto_update').onchange = updateOTAOptions;"
					  "</script>");

	// Dieselbe Rechnung wie sample_spacing_ms() in der Firmware. Die Reserve haengt
	// davon ab, ob der Feinstaubsensor laeuft, deshalb wird sie hier eingesetzt.
	page_content += F("<script>"
		"var RES=");
	page_content += String((cfg::sds_read ? READINGTIME_SDS_MS : 0) + SEND_RESERVE_EXTRA_MS);
	page_content += F(",MAXN=");
	page_content += String(AVERAGING_COUNT_MAX);
	seite_senden(page_content);
	server.sendContent_P(PSTR(";"
		"function messAbstand(){"
		"var a1=$('sending_intervall_ms'),a2=$('averaging_count'),o=$('mess_abstand');"
		"if(!a1||!a2||!o){return;}"
		"var iv=parseInt(a1.value,10)*1000;"
		"var n=parseInt(a2.value,10);"
		"if(!iv||!n||n<1||n>MAXN){o.innerHTML='&ndash;';return;}"
		"var nutz=iv;if(nutz>RES+n*500){nutz-=RES;}"
		"var a=Math.max(Math.floor(nutz/n),500);"
		"var t=(a/1000).toFixed(2)+' s';"
		"var dht=$('dht_read');"
		"if(a<3000&&dht&&dht.checked){t+=' &ndash; zu kurz, der DHT22 braucht mindestens 3 s';o.style.color='#c00';}"
		"else{o.style.color='';}"
		"o.innerHTML=t;}"
		// Wie die Auswertung beim Speichern: "x;y", eine einzelne Zahl gilt fuer Bereich 1.
		"function bereiche(){"
		"var f=$('soil_sensor_counts');if(!f){return;}"
		"var t=f.value.split(';');"
		"zeigen('bereich1',(parseInt(t[0],10)||0)>0);"
		"zeigen('bereich2',t.length>1&&(parseInt(t[1],10)||0)>0);}"
		"function zeigen(k,an){"
		"var r=document.getElementsByClassName(k);"
		"for(var i=0;i<r.length;i++){r[i].style.display=an?'':'none';}}"
		// Teile, die zu Sensoren gehoeren, siehe nur_mit_sensor(). Der Messabstand haengt
		// am DHT22 und wird deshalb mit neu berechnet.
		"function sensoren(){"
		"var a=document.querySelectorAll('[data-sensor]');"
		"for(var i=0;i<a.length;i++){var e=a[i],an=false,k=e.getAttribute('data-sensor').split(' ');"
		"for(var j=0;j<k.length;j++){var c=$(k[j]);if(c&&c.checked){an=true;}}"
		"e.style.display=an?'':'none';}"
		"messAbstand();d7();}"
		// D7: DHT22 und DS18B20 belegen denselben Pin und schliessen sich aus. Mit dem
		// Bodenfeuchtesensor zusammen ist einer von ihnen nur bei einem einzelnen Sensor in
		// Bereich 1 zulaessig, ohne Multiplexer und ohne Bereich 2. d7problem() liefert den
		// Grund, wenn die Auswahl das verletzt; d7wahl() nimmt einen solchen Haken sofort
		// zurueck, d7() zeigt den Hinweis, und pruefe() im Skript am Seitenende laesst
		// das Speichern nicht zu.
		"function d7anzahl(){var c=$('soil_sensor_counts'),t=c?c.value.split(';'):['0'];"
		"return [parseInt(t[0],10)||0,t.length>1?(parseInt(t[1],10)||0):0];}"
		"function d7problem(){var a=$('dht_read'),b=$('ds18b20_read'),s=$('soil_read'),n=d7anzahl();"
		"if(a&&a.checked&&b&&b.checked){return 'DHT22 und DS18B20 schließen sich aus (gemeinsamer Pin D7).';}"
		"var x=a&&a.checked?'DHT22':b&&b.checked?'DS18B20':'';"
		"if(x&&s&&s.checked&&(n[1]>0||n[0]+n[1]>1)){return x+' ist nur mit einem einzelnen Bodenfeuchtesensor in Bereich 1 möglich, ohne Multiplexer und ohne Bereich 2.';}"
		"return '';}"
		"function d7(){var w=$('d7_warnung');if(!w){return;}"
		"var p=d7problem(),a=$('dht_read'),b=$('ds18b20_read'),s=$('soil_read');"
		"if(p){w.innerHTML='<b>Nicht möglich:</b> '+p+' Gespeichert werden kann erst nach einer Änderung.';w.style.color='#b33';w.style.display='';return;}"
		"var x=a&&a.checked?'DHT22':b&&b.checked?'DS18B20':'';"
		"if(x&&s&&s.checked){w.innerHTML='<b>Hinweis:</b> Mit '+x+' ist nur ein Bodenfeuchtesensor in Bereich 1 möglich, ohne Multiplexer und ohne Bereich 2.';"
		"w.style.color='';w.style.display='';}"
		"else{w.style.display='none';}}"
		"function d7wahl(ev){var e=ev.target;if(!e.checked){return;}var p=d7problem();if(!p){return;}"
		"e.checked=false;sensoren();var w=$('d7_warnung');w.innerHTML='<b>Nicht möglich:</b> '+p;w.style.color='#b33';w.style.display='';}"
		// Der Skriptblock steht vor den Eingabefeldern, deshalb erst nach dem Aufbau
		// der Seite binden - sonst sind die Elemente noch nicht da und die Anzeige
		// bleibt leer.
		"window.addEventListener('DOMContentLoaded',function(){"
		"messAbstand();"
		"$('sending_intervall_ms').oninput=messAbstand;"
		"$('averaging_count').oninput=messAbstand;"
		"var s=$('soil_sensor_counts');if(s){bereiche();s.oninput=function(){bereiche();d7();};}"
		"var b=document.querySelectorAll(\"input[type='checkbox']\");"
		"for(var i=0;i<b.length;i++){b[i].addEventListener('change',sensoren);}"
		"d7();['dht_read','ds18b20_read','soil_read'].forEach(function(i){var e=$(i);if(e){e.addEventListener('change',d7wahl);}});"
		"});"
		"</script>"));

	page_content += FPSTR(WEB_BR_LF_B);
	page_content += FPSTR(INTL_AB_HIER_NUR_ANDERN);
	page_content += FPSTR(WEB_B_BR);
	page_content += FPSTR(BR_TAG);

	add_form_checkbox(Config_powersave, FPSTR(INTL_POWERSAVE));
	page_content += FPSTR(TABLE_TAG_OPEN);
	add_form_input(page_content, Config_debug, FPSTR(INTL_DEBUG_LEVEL), 4);
	add_form_input(page_content, Config_sending_intervall_ms, FPSTR(INTL_MEASUREMENT_INTERVAL), 4);
	add_form_input(page_content, Config_averaging_count, F("Messungen je Sendeintervall"), 4);
	// Der Abstand ergibt sich aus beiden Feldern und ist zugleich die Reaktionszeit der
	// Pumpensteuerung. Er wird unten per Skript mitgerechnet, damit beim Eintragen
	// sofort sichtbar ist, was die Eingabe bedeutet.
	page_content += F("<tr><td>Abstand der Messungen (zugleich Reaktionszeit der Pumpe):&nbsp;</td>"
		"<td id='mess_abstand' style='font-weight:700'>&ndash;</td></tr>");
	add_form_input(page_content, Config_time_for_wifi_config, FPSTR(INTL_DURATION_ROUTER_MODE), 4);
	page_content += FPSTR(TABLE_TAG_CLOSE_BR);

	// Reiter "Bodenfeuchte": Sensoren, Pumpengrenzen, Kalibrierung und die beiden Bereiche.
	// Er steht in der Reiterleiste vorn; wo das Panel im Dokument steht, spielt keine Rolle.
	seite_senden(page_content);
	page_content += tmpl(FPSTR(WEB_DIV_PANEL), String(5));
	// D7 teilen sich Pumpe 2, DHT22 und DS18B20. Mit einem der beiden Sensoren ist nur ein
	// Bodenfeuchtesensor in Bereich 1 moeglich. Erwaehnt wird nur ein gewaehlter Sensor.
	page_content += cfg::dht_read
		? F("<p data-sensor='dht_read'>")
		: F("<p data-sensor='dht_read' style='display:none'>");
	page_content += F("<b>Hinweis:</b> DHT22 ist gewählt. Möglich ist dann nur ein Bodenfeuchtesensor in Bereich 1, ohne Multiplexer und ohne Bereich 2.</p>");
	page_content += cfg::ds18b20_read
		? F("<p data-sensor='ds18b20_read'>")
		: F("<p data-sensor='ds18b20_read' style='display:none'>");
	page_content += F("<b>Hinweis:</b> DS18B20 ist gewählt. Möglich ist dann nur ein Bodenfeuchtesensor in Bereich 1, ohne Multiplexer und ohne Bereich 2.</p>");
	page_content += FPSTR(TABLE_TAG_OPEN);
	page_content += F("<tr><td title='Sensoren je Bereich als x;y, zusammen höchstens 8. Eine einzelne Zahl gilt für Bereich 1'>Anzahl Sensoren Bereich 1;Bereich 2:&nbsp;</td><td style='width:4em'><input type='text' name='soil_sensor_counts' id='soil_sensor_counts' placeholder='x;y' style='width:4em;box-sizing:border-box' value='");
	page_content += String(cfg::soil_zone_1_sensor_count) + F(";") + String(cfg::soil_zone_2_sensor_count);
	page_content += F("' maxlength='4'/></td></tr>");
	add_form_input(page_content, Config_pump_auto_max_minutes, F("max. Pumpenlaufzeit Automatik (Min. je Stunde)"), 4);
	add_form_input(page_content, Config_pump_auto_burst_minutes, F("max. Laufzeit am Stück (Min.)"), 4);
	add_form_input(page_content, Config_pump_auto_soak_minutes, F("Sickerpause nach Bewässerung (Min.)"), 4);
	// [ZISTERNE-KRITISCH] Zusaetzliche Obergrenzen, jeweils 0 = abgeschaltet.
	add_form_input(page_content, Config_pump_auto_max_minutes_24h, F("max. Pumpenlaufzeit Automatik (Min. je 24 h, 0=unbegrenzt)"), 4);
	add_form_input(page_content, Config_pump_manual_max_minutes, F("max. Dauer Handbetrieb (Min., 0=unbegrenzt)"), 4);
	add_form_input(page_content, Config_pump_dry_run_minutes, F("Trockenlaufsperre nach (Min. ohne Feuchteanstieg, 0=keine Sperre)"), 4);
	add_form_input(page_content, Config_pump_effect_min_percent, F("minimaler Feuchteanstieg je Lauf (%)"), 4);
	// Die Zeilen tragen Tooltips und Bereiche; in zwei Stuecken senden, damit keines
	// mehr als etwa 4 KB am Stueck im RAM braucht.
	seite_senden(page_content);
	// Die Kalibrierung gilt fuer alle Sensoren, deshalb vor den Bereichen.
	add_form_input(page_content, Config_soil_dry_raw_value, FPSTR(INTL_SOIL_DRY_RAW_VALUE), 4);
	add_form_input(page_content, Config_soil_wet_raw_value, FPSTR(INTL_SOIL_WET_RAW_VALUE), 4);
	// Je Bereich drei Zeilen: Betriebsart der Pumpe, Bezeichnung und Wert fett, dann
	// die beiden Schwellen. Ohne Sensoren im Bereich sind die Zeilen ausgeblendet,
	// bleiben aber im Formular - so gehen ihre Werte beim Speichern nicht verloren.
	// bereiche() im Skript oben blendet sie ein, sobald im Feld "Anzahl Sensoren"
	// eine Anzahl steht.
	auto add_bereich = [&page_content](const uint8_t bereich, const unsigned anzahl,
		const ConfigShapeId pumpe, const __FlashStringHelper *pumpe_text,
		const ConfigShapeId an_unter, const __FlashStringHelper *an_text,
		const ConfigShapeId aus_ueber, const __FlashStringHelper *aus_text)
	{
		String zeilen;
		add_form_input(zeilen, pumpe, pumpe_text, 4);
		zeilen.replace(String(pumpe_text) + F(":&nbsp;</td>"),
			String(F("<b>")) + String(pumpe_text) + F("</b>:&nbsp;</td>"));
		zeilen.replace(F("min-width:2.5em;"), F("min-width:2.5em;font-weight:700;"));
		add_form_input(zeilen, an_unter, an_text, 4);
		add_form_input(zeilen, aus_ueber, aus_text, 4);
		String tr(F("<tr class='bereich"));
		tr += String(bereich);
		tr += anzahl ? F("'>") : F("' style='display:none'>");
		zeilen.replace(F("<tr>"), tr);
		page_content += zeilen;
	};
	add_bereich(1, cfg::soil_zone_1_sensor_count,
		Config_pump_manual, F("Pumpe Bereich 1 (0=aus, 1=an, 2=auto)"),
		Config_soil_low_percentage, FPSTR(INTL_SOIL_LOW),
		Config_soil_high_percentage, FPSTR(INTL_SOIL_HIGH));
	add_bereich(2, cfg::soil_zone_2_sensor_count,
		Config_pump_2_manual, F("Pumpe Bereich 2 (0=aus, 1=an, 2=auto)"),
		Config_soil_zone_2_low_percentage, F("Bodenfeuchte Bereich 2: Pumpe an unter (%)"),
		Config_soil_zone_2_high_percentage, F("Bodenfeuchte Bereich 2: Pumpe aus über (%)"));
	page_content += FPSTR(TABLE_TAG_CLOSE_BR);

	server.sendContent(page_content);

	page_content = tmpl(FPSTR(WEB_DIV_PANEL), String(3));
	add_form_checkbox_sensor(Config_sds_read, FPSTR(INTL_SDS011));
	add_form_checkbox_sensor(Config_hpm_read, FPSTR(INTL_HPM));
	add_form_checkbox_sensor(Config_sps30_read, FPSTR(INTL_SPS30));

	server.sendContent(page_content);
	page_content = emptyString;

	add_form_checkbox_sensor(Config_dht_read, FPSTR(INTL_DHT22));
	add_form_checkbox_sensor(Config_soil_read, FPSTR(INTL_SOIL));
	// Hinweis zu D7, gefuellt von d7() und d7wahl() im Skript: DHT22 und DS18B20 belegen
	// denselben Pin und schliessen sich aus. Mit dem Bodenfeuchtesensor zusammen ist einer
	// von ihnen nur bei einem einzelnen Sensor in Bereich 1 zulaessig - ohne Multiplexer
	// und ohne Bereich 2, dessen Pumpe ebenfalls D7 nutzt.
	page_content += F("<p id='d7_warnung' style='display:none;color:#b33'></p>");
	add_form_checkbox_sensor(Config_htu21d_read, FPSTR(INTL_HTU21D));
	add_form_checkbox_sensor(Config_bmx280_read, FPSTR(INTL_BMX280));
	add_form_checkbox_sensor(Config_sht3x_read, FPSTR(INTL_SHT3X));
	add_form_checkbox_sensor(Config_scd30_read, FPSTR(INTL_SCD30));

	server.sendContent(page_content);
	page_content = emptyString;

	add_form_checkbox_sensor(Config_dnms_read, FPSTR(INTL_DNMS));
	page_content += FPSTR(TABLE_TAG_OPEN);
	{
		// Die Temperaturkorrektur gilt fuer DHT22, BMP/BME280 und DS18B20, die Hoehe fuer
		// den Luftdruck auf Meereshoehe von BMP180 und BMP/BME280.
		String z;
		add_form_input(z, Config_dnms_correction, FPSTR(INTL_DNMS_CORRECTION), LEN_DNMS_CORRECTION - 1);
		nur_mit_sensor(z, F("dnms_read"), cfg::dnms_read);
		page_content += z;
		z = emptyString;
		add_form_input(z, Config_temp_correction, FPSTR(INTL_TEMP_CORRECTION), LEN_TEMP_CORRECTION - 1);
		nur_mit_sensor(z, F("dht_read bmx280_read ds18b20_read"), cfg::dht_read || cfg::bmx280_read || cfg::ds18b20_read);
		page_content += z;
		z = emptyString;
		add_form_input(z, Config_height_above_sealevel, FPSTR(INTL_HEIGHT_ABOVE_SEALEVEL), LEN_HEIGHT_ABOVE_SEALEVEL - 1);
		nur_mit_sensor(z, F("bmp_read bmx280_read"), cfg::bmp_read || cfg::bmx280_read);
		page_content += z;
	}
	page_content += FPSTR(TABLE_TAG_CLOSE_BR);

	page_content += FPSTR(WEB_BR_LF_B);
	page_content += FPSTR(INTL_MORE_SENSORS);
	page_content += FPSTR(WEB_B_BR);

	add_form_checkbox_sensor(Config_ds18b20_read, FPSTR(INTL_DS18B20));
	add_form_checkbox_sensor(Config_pms_read, FPSTR(INTL_PMS));
	add_form_checkbox_sensor(Config_npm_read, FPSTR(INTL_NPM));
	page_content += cfg::npm_read ? F("<span data-sensor='npm_read'>") : F("<span data-sensor='npm_read' style='display:none'>");
	add_form_checkbox_sensor(Config_npm_fulltime, FPSTR(INTL_NPM_FULLTIME));
	page_content += F("</span>");
	add_form_checkbox_sensor(Config_ips_read, FPSTR(INTL_IPS));
	add_form_checkbox_sensor(Config_bmp_read, FPSTR(INTL_BMP180));
	add_form_checkbox(Config_gps_read, FPSTR(INTL_NEO6M));

	server.sendContent(page_content);
	page_content = tmpl(FPSTR(WEB_DIV_PANEL), String(4));

	page_content += tmpl(FPSTR(INTL_SEND_TO), F("APIs"));
	page_content += FPSTR(BR_TAG);
	page_content += form_checkbox(Config_send2dusti, FPSTR(WEB_SENSORCOMMUNITY), false);
	page_content += FPSTR(WEB_NBSP_NBSP_BRACE);
	page_content += form_checkbox(Config_ssl_dusti, FPSTR(WEB_HTTPS), false);
	page_content += FPSTR(WEB_BRACE_BR);
	page_content += form_checkbox(Config_send2madavi, FPSTR(WEB_MADAVI), false);
	page_content += FPSTR(WEB_NBSP_NBSP_BRACE);
	page_content += form_checkbox(Config_ssl_madavi, FPSTR(WEB_HTTPS), false);
	page_content += FPSTR(WEB_BRACE_BR);
	add_form_checkbox(Config_send2csv, FPSTR(WEB_CSV));
	add_form_checkbox(Config_send2fsapp, FPSTR(WEB_FEINSTAUB_APP));
	add_form_checkbox(Config_send2aircms, FPSTR(WEB_AIRCMS));
	add_form_checkbox(Config_send2sensemap, FPSTR(WEB_OPENSENSEMAP));

	server.sendContent(page_content);
	page_content = emptyString;

	page_content += FPSTR(TABLE_TAG_OPEN);
	add_form_input(page_content, Config_senseboxid, F("senseBox&nbsp;ID"), LEN_SENSEBOXID - 1);
	// Feld laenger als der Schluessel: Der Browser soll nichts still abschneiden, geprueft
	// wird beim Speichern. Angezeigt wird nur, ob ein Schluessel vorhanden ist.
	add_form_input(page_content, Config_sensemap_access_token,
				   cfg::sensemap_access_token[0] != '\0' ? F("openSenseMap API-Schlüssel (gesetzt)")
														 : F("openSenseMap API-Schlüssel (nicht gesetzt)"),
				   2 * LEN_CFG_PASSWORD);
	{
		// Die Sensor-IDs nur fuer gewaehlte Sensoren. Die Aussenluftfeuchte stammt vom
		// BME280, Bodenfeuchte und Pumpenstatus gibt es nur mit Bodensensor.
		String z;
		add_form_input(z, Config_sensemap_id_sds_p1, F("SDS011 PM10 Sensor-ID"), LEN_SENSEMAP_ID - 1);
		add_form_input(z, Config_sensemap_id_sds_p2, F("SDS011 PM2.5 Sensor-ID"), LEN_SENSEMAP_ID - 1);
		nur_mit_sensor(z, F("sds_read"), cfg::sds_read);
		page_content += z;
		z = emptyString;
		add_form_input(z, Config_sensemap_id_temperature, F("DHT22 Temp. Sensor-ID"), LEN_SENSEMAP_ID - 1);
		add_form_input(z, Config_sensemap_id_humidity, F("DHT22 Feuchte Sensor-ID"), LEN_SENSEMAP_ID - 1);
		nur_mit_sensor(z, F("dht_read"), cfg::dht_read);
		page_content += z;
		z = emptyString;
		add_form_input(z, Config_sensemap_id_bme280_temperature, F("BME280 Temp. Sensor-ID"), LEN_SENSEMAP_ID - 1);
		add_form_input(z, Config_sensemap_id_bme280_humidity, F("BME280 Feuchte Sensor-ID"), LEN_SENSEMAP_ID - 1);
		add_form_input(z, Config_sensemap_id_bme280_pressure, F("BME280 Druck Sensor-ID"), LEN_SENSEMAP_ID - 1);
		add_form_input(z, Config_sensemap_id_outdoor_humidity, F("Außenluftfeuchte Sensor-ID"), LEN_SENSEMAP_ID - 1);
		nur_mit_sensor(z, F("bmx280_read"), cfg::bmx280_read);
		page_content += z;
		z = emptyString;
		add_form_input(z, Config_sensemap_id_soil_humidity, F("Bodenfeuchte Sensor-ID"), LEN_SENSEMAP_ID - 1);
		add_form_input(z, Config_sensemap_id_pump_state, F("Pumpenstatus Sensor-ID"), LEN_SENSEMAP_ID - 1);
		nur_mit_sensor(z, F("soil_read"), cfg::soil_read);
		page_content += z;
	}

	server.sendContent(page_content);
	page_content = FPSTR(TABLE_TAG_CLOSE_BR);
	page_content += FPSTR(BR_TAG);
	page_content += form_checkbox(Config_send2custom, FPSTR(INTL_SEND_TO_OWN_API), false);
	page_content += FPSTR(WEB_NBSP_NBSP_BRACE);
	page_content += form_checkbox(Config_ssl_custom, FPSTR(WEB_HTTPS), false);
	page_content += FPSTR(WEB_BRACE_BR);

	server.sendContent(page_content);
	page_content = FPSTR(TABLE_TAG_OPEN);
	add_form_input(page_content, Config_host_custom, FPSTR(INTL_SERVER), LEN_HOST_CUSTOM - 1);
	add_form_input(page_content, Config_url_custom, FPSTR(INTL_PATH), LEN_URL_CUSTOM - 1);
	add_form_input(page_content, Config_port_custom, FPSTR(INTL_PORT), MAX_PORT_DIGITS);
	add_form_input(page_content, Config_user_custom, FPSTR(INTL_USER), LEN_USER_CUSTOM - 1);
	add_form_input(page_content, Config_pwd_custom, FPSTR(INTL_PASSWORD), LEN_CFG_PASSWORD - 1);
	page_content += FPSTR(TABLE_TAG_CLOSE_BR);

	page_content += FPSTR(BR_TAG);

	server.sendContent(page_content);
	page_content = form_checkbox(Config_send2influx, tmpl(FPSTR(INTL_SEND_TO), F("InfluxDB")), false);

	page_content += FPSTR(WEB_NBSP_NBSP_BRACE);
	page_content += form_checkbox(Config_ssl_influx, FPSTR(WEB_HTTPS), false);
	page_content += FPSTR(WEB_BRACE_BR);
	page_content += FPSTR(TABLE_TAG_OPEN);
	add_form_input(page_content, Config_host_influx, FPSTR(INTL_SERVER), LEN_HOST_INFLUX - 1);
	add_form_input(page_content, Config_url_influx, FPSTR(INTL_PATH), LEN_URL_INFLUX - 1);
	add_form_input(page_content, Config_port_influx, FPSTR(INTL_PORT), MAX_PORT_DIGITS);
	add_form_input(page_content, Config_user_influx, FPSTR(INTL_USER), LEN_USER_INFLUX - 1);
	add_form_input(page_content, Config_pwd_influx, FPSTR(INTL_PASSWORD), LEN_PASS_INFLUX - 1);
	add_form_input(page_content, Config_measurement_name_influx, FPSTR(INTL_MEASUREMENT), LEN_MEASUREMENT_NAME_INFLUX - 1);
	page_content += FPSTR(TABLE_TAG_CLOSE_BR);
	page_content += F("</div></div>");
	page_content += FPSTR(WEB_BR_FORM);
	page_content += F("<form id='neustart_form' method='POST' action='/reset'></form>");
	// Vor dem Absenden pruefen, ob eine geaenderte Einstellung erst nach einem Neustart
	// wirkt; dann fragt der Hinweis nach. Die Liste stammt aus sofort_wirksam(), Seite
	// und Firmware teilen also dieselbe Einteilung. Ohne Skript entscheidet die Firmware
	// allein und startet bei Bedarf neu, siehe webserver_config_send_body_post().
	page_content += F("<script>var NEU=[");
	bool erster_schluessel = true;
	for (unsigned e = 0; e < sizeof(configShape) / sizeof(configShape[0]); ++e)
	{
		ConfigShapeEntry c;
		memcpy_P(&c, &configShape[e], sizeof(ConfigShapeEntry));
		if (sofort_wirksam(c.cfg_key()))
		{
			continue;
		}
		if (!erster_schluessel)
		{
			page_content += ',';
		}
		page_content += '\'';
		page_content += c.cfg_key();
		page_content += '\'';
		erster_schluessel = false;
	}
	// Vor dem Absenden prueft das Skript die Bereiche (data-min/data-max aus
	// eingabe_bereich()), die Reihenfolge der Schwellen und Rohwerte und das Format der
	// Sensoranzahl; ungueltige Felder werden rot markiert und nichts wird gesendet. Dann
	// fragt es nach, falls eine Aenderung einen Neustart braucht. Uebernommen wird per
	// fetch, die Seite bleibt stehen. Weicht ein gespeicherter Wert von der Eingabe ab,
	// hat die Firmware korrigiert - das Feld wird orange markiert. Die gespeicherten
	// Werte gelten danach als neuer Ausgangsstand. Nach einem Neustart laedt die Seite
	// neu, sobald das Geraet wieder antwortet. Ohne fetch bleibt es beim gewoehnlichen
	// Absenden, Pruefung und Rueckfrage gelten trotzdem.
	seite_senden(page_content);
	server.sendContent_P(PSTR("];"
					  "(function(){"
					  "var g=function(i){return document.getElementById(i);};"
					  "var f=document.querySelector(\"form[action='/config']\"),h=g('neustart_hinweis'),m=g('meldung'),r=g('neustart_form');"
					  "if(!f||!h||!m){return;}"
					  "var ajax=!!(window.fetch&&window.FormData&&window.URLSearchParams),bestaetigt=false,uhr=null;"
					  "function esc(t){return String(t).replace(/&/g,'&amp;').replace(/</g,'&lt;').replace(/>/g,'&gt;');}"
					  "function geaendert(){"
					  "for(var i=0;i<f.elements.length;i++){var e=f.elements[i];"
					  "if(NEU.indexOf(e.name)<0){continue;}"
					  "if(e.type=='checkbox'||e.type=='radio'){if(e.checked!=e.defaultChecked){return true;}}"
					  "else if(e.tagName=='SELECT'){for(var j=0;j<e.options.length;j++){if(e.options[j].selected!=e.options[j].defaultSelected){return true;}}}"
					  "else if(e.type!='hidden'&&e.value!=e.defaultValue){return true;}}"
					  "return false;}"
					  "function zeige(t,art,ms){clearTimeout(uhr);m.innerHTML=t;"
					  "m.style.background=art=='ok'?'#2a9':art=='warn'?'#d80':'#b33';m.style.opacity=1;"
					  "if(ms){uhr=setTimeout(function(){m.style.opacity=0;},ms);}}"
					  "function titel(e){var td=e.parentNode&&e.parentNode.previousElementSibling,t='';"
					  "if(!td){return e.name;}"
					  "for(var i=0;i<td.childNodes.length;i++){var n=td.childNodes[i];"
					  "if(!(n.classList&&n.classList.contains('feldhinweis'))){t+=n.textContent;}}"
					  "return t.replace(/:\\s*$/,'').trim();}"
					  "function entmarke(e){e.classList.remove('fehl');e.classList.remove('korr');"
					  "if(e._h&&e._h.parentNode){e._h.parentNode.removeChild(e._h);}e._h=null;}"
					  "function markiere(e,art,t){entmarke(e);e.classList.add(art);var td=e.parentNode&&e.parentNode.previousElementSibling;"
					  "if(td){var s=document.createElement('span');s.className='feldhinweis '+art;s.textContent=t;td.appendChild(s);e._h=s;}}"
					  "function aufraeumen(nurFehler){var a=f.querySelectorAll(nurFehler?'input.fehl':'input.fehl,input.korr');"
					  "for(var i=0;i<a.length;i++){entmarke(a[i]);}}"
					  // Beim Tippen (tippen=true) bleibt offen, was durch Weitertippen noch gueltig
					  // werden kann: ein leeres Feld und ein Wert unter dem Minimum (1 auf dem Weg
					  // zu 15). Minuszeichen, negative Werte, Werte ueber dem Maximum und Buchstaben
					  // gelten sofort als Fehler; den Rest prueft das Verlassen des Felds.
					  "function feldFehler(e,tippen){var v=e.value.trim(),n=Number(v),lo=Number(e.dataset.min),hi=Number(e.dataset.max),t='zulässig: '+lo+' bis '+hi;"
					  "if(e.validity&&e.validity.badInput){return t;}"
					  "if(v===''){return tippen?'':t;}"
					  "if(!isFinite(n)||Math.floor(n)!==n||n>hi||(n<0&&lo>=0)){return t;}"
					  "if(n<lo){return tippen?'':t;}"
					  "return '';}"
					  "function pruefe(tippen){var fehler=[],z=f.querySelectorAll('input[data-min]');"
					  "for(var i=0;i<z.length;i++){var e=z[i],t=feldFehler(e,tippen);if(t){fehler.push(titel(e)+' ('+t+')');markiere(e,'fehl',t);}}"
					  "var paar=function(a,b,t,gleich){var x=f.querySelector(\"input[name='\"+a+\"']\"),y=f.querySelector(\"input[name='\"+b+\"']\");"
					  "if(!x||!y||x.classList.contains('fehl')||y.classList.contains('fehl')||x.value.trim()===''||y.value.trim()===''){return;}"
					  "var nx=Number(x.value),ny=Number(y.value);"
					  "if(nx>ny||(gleich&&nx==ny)){fehler.push(titel(x)+' / '+titel(y)+' ('+t+')');markiere(x,'fehl',t);markiere(y,'fehl',t);}};"
					  "paar('soil_low_percentage','soil_high_percentage','die Einschaltschwelle muss unter der Ausschaltschwelle liegen',false);"
					  "paar('soil_zone_2_low_percentage','soil_zone_2_high_percentage','die Einschaltschwelle muss unter der Ausschaltschwelle liegen',false);"
					  "paar('soil_wet_raw_value','soil_dry_raw_value','der Rohwert für 100 % muss unter dem für 0 % liegen',true);"
					  "var c=f.querySelector(\"input[name='soil_sensor_counts']\");"
					  "if(c){var mm=/^\\s*(\\d+)\\s*(?:;\\s*(\\d+)\\s*)?$/.exec(c.value),offen=tippen&&/^\\s*\\d*\\s*;?\\s*$/.test(c.value);"
					  "if((!mm&&!offen)||(mm&&Number(mm[1])+Number(mm[2]||0)>8)){var t='Format x;y, zusammen höchstens 8';"
					  "fehler.push(titel(c)+' ('+t+')');markiere(c,'fehl',t);}}"
					  // Regel zu D7 wie d7problem() im Skript des Reiters Weitere Einstellungen.
					  // Betrifft sie die Sensoranzahl, wird auch das Feld markiert.
					  "if(typeof d7problem=='function'){var p7=d7problem();if(p7){fehler.push(p7);"
					  "if(c&&!c.classList.contains('fehl')&&p7.indexOf('Bodenfeuchtesensor')>=0){"
					  "markiere(c,'fehl','mit '+(g('dht_read')&&g('dht_read').checked?'DHT22':'DS18B20')+' nur ein Sensor in Bereich 1');}}}"
					  "return fehler;}"
					  // Waehrend der Eingabe: Fehlermarken neu bilden; eine Korrekturmarke der
					  // Firmware verschwindet, sobald das Feld bearbeitet wird.
					  "f.addEventListener('input',function(ev){var e=ev.target;"
					  "if(e&&e.classList&&e.classList.contains('korr')){entmarke(e);}aufraeumen(true);pruefe(true);});"
					  "f.addEventListener('change',function(){aufraeumen(true);pruefe(false);});"
					  "function warte(){var t0=Date.now();"
					  "var v=function(){var c=window.AbortController?new AbortController():null,z=setTimeout(function(){if(c){c.abort();}},3000);"
					  "fetch('/values?nur_werte=1',{cache:'no-store',signal:c?c.signal:undefined})"
					  ".then(function(a){clearTimeout(z);if(!a.ok){throw a.status;}location.reload();})"
					  ".catch(function(){clearTimeout(z);if(Date.now()-t0<90000){setTimeout(v,2000);}"
					  "else{zeige(m.innerHTML+'<p>Das Gerät meldet sich nicht zurück. Bitte die Seite später neu laden.</p>','fehler',0);}});};"
					  "setTimeout(v,5000);}"
					  "function senden(){var gesendet={};"
					  "for(var i=0;i<f.elements.length;i++){var e=f.elements[i];"
					  "if(e.name&&e.type!='hidden'&&e.type!='checkbox'&&e.type!='radio'){gesendet[e.name]=e.value;}}"
					  "fetch('/config?ajax=1',{method:'POST',body:new URLSearchParams(new FormData(f))})"
					  ".then(function(a){if(!a.ok){throw a.status;}return a.json();})"
					  ".then(function(a){"
					  "if(a.neustart){zeige(a.meldung+'<p>Die Seite lädt danach neu.</p>','warn',0);warte();return;}"
					  "var korr=0;"
					  "for(var k in a.werte){var e=f.querySelector(\"input[name='\"+k+\"']:not([type=hidden])\");if(!e){continue;}"
					  "var alt=gesendet[k],neu=String(a.werte[k]),gleich=true;"
					  "if(alt!==undefined){gleich=k=='soil_sensor_counts'?(alt.indexOf(';')<0?alt+';0':alt).replace(/\\s/g,'')==neu:Number(alt)===Number(neu);}"
					  "if(!gleich){markiere(e,'korr','korrigiert auf '+neu);korr++;}"
					  "e.value=neu;}"
					  "for(var i=0;i<f.elements.length;i++){var e=f.elements[i];"
					  "if(e.type=='password'){e.value='';}"
					  "if(e.type=='checkbox'||e.type=='radio'){e.defaultChecked=e.checked;}"
					  "else if(e.tagName=='SELECT'){for(var j=0;j<e.options.length;j++){e.options[j].defaultSelected=e.options[j].selected;}}"
					  "else if(e.type!='hidden'&&e.type!='submit'&&e.type!='button'){e.defaultValue=e.value;}}"
					  "var warn=korr>0||a.meldung.indexOf('Hinweis')>=0;"
					  "zeige(a.meldung,warn?'warn':'ok',warn?6000:2000);"
					  "if(typeof bereiche=='function'){bereiche();}"
					  "if(typeof messAbstand=='function'){messAbstand();}})"
					  ".catch(function(){zeige('<p>Keine Antwort vom Gerät. Die Werte wurden womöglich nicht übernommen.</p>','fehler',6000);});}"
					  "f.addEventListener('submit',function(ev){"
					  "aufraeumen(false);var fehler=pruefe(false);"
					  "if(fehler.length){ev.preventDefault();zeige('<p>Nicht übernommen. Bitte prüfen:</p><p>'+fehler.map(esc).join('<br>')+'</p>','fehler',6000);return;}"
					  "if(!bestaetigt&&geaendert()){ev.preventDefault();m.style.opacity=0;h.hidden=false;return;}"
					  "if(ajax){ev.preventDefault();bestaetigt=false;senden();}});"
					  "g('neustart_ok').onclick=function(){h.hidden=true;if(ajax){senden();}else{bestaetigt=true;HTMLFormElement.prototype.submit.call(f);}};"
					  "g('neustart_abbruch').onclick=function(){h.hidden=true;};"
					  "if(r&&ajax){r.addEventListener('submit',function(ev){ev.preventDefault();"
					  "fetch('/reset?ajax=1',{method:'POST'})"
					  ".then(function(){zeige('<p>Sensor wird neu gestartet. Die Seite lädt danach neu.</p>','warn',0);warte();})"
					  ".catch(function(){zeige('<p>Keine Antwort vom Gerät.</p>','fehler',6000);});});}"
					  "})();"
					  "</script>"));
	if (wificonfig_loop)
	{ // scan for wlan ssids
		server.sendContent_P(PSTR("<script>window.setTimeout(load_wifi_list,1000);</script>"));
	}
}

// Uebernimmt den API-Schluessel der openSenseMap. Er geht unveraendert in eine Kopfzeile,
// deshalb sind nur druckbare Zeichen ohne Leerzeichen erlaubt. Ungueltige Eingaben
// werden gemeldet statt gekuerzt, der bisherige Schluessel bleibt dann erhalten.
static void sensemap_schluessel_speichern(String eingabe, String &meldung)
{
	eingabe.trim();
	if (!eingabe.length())
	{
		return;
	}
	if (eingabe == F("-"))
	{
		cfg::sensemap_access_token[0] = '\0';
		meldung += F("<p><b>Hinweis:</b> openSenseMap API-Schlüssel gelöscht.</p>");
		return;
	}
	bool gueltig = eingabe.length() < sizeof(cfg::sensemap_access_token);
	for (unsigned i = 0; gueltig && i < eingabe.length(); ++i)
	{
		gueltig = eingabe[i] > ' ' && eingabe[i] < 127;
	}
	if (!gueltig)
	{
		meldung += F("<p><b>Fehler:</b> openSenseMap API-Schlüssel nicht gespeichert: zu lang oder ungültige Zeichen.</p>");
		return;
	}
	strcpy(cfg::sensemap_access_token, eingabe.c_str());
}

static bool webserver_config_send_body_post(String &page_content)
{
	String masked_pwd;
	const uint32_t neustart_vorher = neustart_pruefsumme();
	bool restart_required = false;
	bool soil_values_adjusted = false;
	bool pump_values_adjusted = false;
	unsigned int soil_dry_raw = 0;
	unsigned int soil_wet_raw = 0;
	unsigned int soil_low = 0;
	unsigned int soil_high = 0;
	unsigned int soil_zone_2_low = 0;
	unsigned int soil_zone_2_high = 0;
	bool soil_low_submitted = false;
	bool soil_high_submitted = false;
	bool soil_zone_2_low_submitted = false;
	bool soil_zone_2_high_submitted = false;
	bool soil_sensor_counts_invalid = false;

	if (server.hasArg(F("soil_sensor_counts")))
	{
		const String sensor_counts(server.arg(F("soil_sensor_counts")));
		const int separator = sensor_counts.indexOf(';');
		const String zone_1_text = separator >= 0 ? sensor_counts.substring(0, separator) : sensor_counts;
		const String zone_2_text = separator >= 0 ? sensor_counts.substring(separator + 1) : emptyString;
		unsigned int zone_1_count = 0;
		unsigned int zone_2_count = 0;
		bool valid = zone_1_text.length() > 0 && (separator < 0 || (separator > 0 && zone_2_text.length() > 0));
		for (uint8_t index = 0; valid && index < zone_1_text.length(); ++index)
		{
			if (!isDigit(zone_1_text[index]))
			{
				valid = false;
			}
			else
			{
				const unsigned int digit = zone_1_text[index] - '0';
				if (zone_1_count > (MAX_SOIL_SENSOR_COUNT - digit) / 10)
				{
					valid = false;
				}
				else
				{
					zone_1_count = zone_1_count * 10 + digit;
				}
			}
		}
		for (uint8_t index = 0; valid && index < zone_2_text.length(); ++index)
		{
			if (!isDigit(zone_2_text[index]))
			{
				valid = false;
			}
			else
			{
				const unsigned int digit = zone_2_text[index] - '0';
				if (zone_2_count > (MAX_SOIL_SENSOR_COUNT - digit) / 10)
				{
					valid = false;
				}
				else
				{
					zone_2_count = zone_2_count * 10 + digit;
				}
			}
		}
		if (valid && zone_1_count + zone_2_count <= MAX_SOIL_SENSOR_COUNT)
		{
			cfg::soil_zone_1_sensor_count = zone_1_count;
			cfg::soil_zone_2_sensor_count = zone_2_count;
		}
		else
		{
			soil_sensor_counts_invalid = true;
		}
	}

	for (unsigned e = 0; e < sizeof(configShape) / sizeof(configShape[0]); ++e)
	{
		ConfigShapeEntry c;
		memcpy_P(&c, &configShape[e], sizeof(ConfigShapeEntry));
		const String s_param(c.cfg_key());
		if (!server.hasArg(s_param))
		{
			continue;
		}
		const String server_arg(server.arg(s_param));

		switch (c.cfg_type)
		{
		case Config_Type_UInt:
		{
			int parsed_value = server_arg.toInt();
			if (c.cfg_key() == FPSTR(CFG_KEY_SOIL_DRY_RAW_VALUE))
			{
				if (parsed_value < 1)
				{
					parsed_value = 1;
					soil_values_adjusted = true;
				}
				soil_dry_raw = parsed_value;
				*(c.cfg_val.as_uint) = parsed_value;
			}
			else if (c.cfg_key() == FPSTR(CFG_KEY_SOIL_WET_RAW_VALUE))
			{
				if (parsed_value < 1)
				{
					parsed_value = 1;
					soil_values_adjusted = true;
				}
				soil_wet_raw = parsed_value;
				*(c.cfg_val.as_uint) = parsed_value;
			}
			else if (c.cfg_key() == FPSTR(CFG_KEY_SOIL_LOW_PERCENTAGE))
			{
				soil_low_submitted = true;
				if (parsed_value < 0)
				{
					parsed_value = 0;
					pump_values_adjusted = true;
				}
				else if (parsed_value > 100)
				{
					parsed_value = 100;
					pump_values_adjusted = true;
				}
				soil_low = parsed_value;
				*(c.cfg_val.as_uint) = parsed_value;
			}
			else if (c.cfg_key() == FPSTR(CFG_KEY_SOIL_HIGH_PERCENTAGE))
			{
				soil_high_submitted = true;
				if (parsed_value < 0)
				{
					parsed_value = 0;
					pump_values_adjusted = true;
				}
				else if (parsed_value > 100)
				{
					parsed_value = 100;
					pump_values_adjusted = true;
				}
				soil_high = parsed_value;
				*(c.cfg_val.as_uint) = parsed_value;
			}
			else if (c.cfg_key() == FPSTR(CFG_KEY_SOIL_ZONE_2_LOW_PERCENTAGE))
			{
				soil_zone_2_low_submitted = true;
				parsed_value = constrain(parsed_value, 0, 100);
				soil_zone_2_low = parsed_value;
				*(c.cfg_val.as_uint) = parsed_value;
			}
			else if (c.cfg_key() == FPSTR(CFG_KEY_SOIL_ZONE_2_HIGH_PERCENTAGE))
			{
				soil_zone_2_high_submitted = true;
				parsed_value = constrain(parsed_value, 0, 100);
				soil_zone_2_high = parsed_value;
				*(c.cfg_val.as_uint) = parsed_value;
			}
			else if (c.cfg_key() == FPSTR(CFG_KEY_SOIL_ZONE_1_SENSOR_COUNT) ||
				c.cfg_key() == FPSTR(CFG_KEY_SOIL_ZONE_2_SENSOR_COUNT))
			{
				if (parsed_value < 0)
				{
					parsed_value = 0;
					soil_values_adjusted = true;
				}
				else if (parsed_value > MAX_SOIL_SENSOR_COUNT)
				{
					parsed_value = MAX_SOIL_SENSOR_COUNT;
					soil_values_adjusted = true;
				}
				*(c.cfg_val.as_uint) = parsed_value;
			}
			else if (c.cfg_key() == FPSTR(CFG_KEY_PUMP_MANUAL) || c.cfg_key() == FPSTR(CFG_KEY_PUMP_2_MANUAL))
			{
				if (parsed_value < 0)
				{
					parsed_value = 0;
					pump_values_adjusted = true;
				}
				else if (parsed_value > 2)
				{
					parsed_value = 2;
					pump_values_adjusted = true;
				}
				*(c.cfg_val.as_uint) = parsed_value;
			}
			// [ZISTERNE-KRITISCH] Begrenzung der neuen Schutzwerte. 0 bedeutet jeweils
			// "abgeschaltet" und ist zugelassen, damit das alte Verhalten erreichbar bleibt.
			else if (c.cfg_key() == FPSTR(CFG_KEY_PUMP_AUTO_MAX_MINUTES_24H))
			{
				if (parsed_value < 0) { parsed_value = 0; pump_values_adjusted = true; }
				else if (parsed_value > 1440) { parsed_value = 1440; pump_values_adjusted = true; }
				*(c.cfg_val.as_uint) = parsed_value;
			}
			else if (c.cfg_key() == FPSTR(CFG_KEY_PUMP_MANUAL_MAX_MINUTES))
			{
				if (parsed_value < 0) { parsed_value = 0; pump_values_adjusted = true; }
				else if (parsed_value > 240) { parsed_value = 240; pump_values_adjusted = true; }
				*(c.cfg_val.as_uint) = parsed_value;
			}
			else if (c.cfg_key() == FPSTR(CFG_KEY_PUMP_DRY_RUN_MINUTES))
			{
				if (parsed_value < 0) { parsed_value = 0; pump_values_adjusted = true; }
				else if (parsed_value > 240) { parsed_value = 240; pump_values_adjusted = true; }
				*(c.cfg_val.as_uint) = parsed_value;
			}
			else if (c.cfg_key() == FPSTR(CFG_KEY_PUMP_EFFECT_MIN_PERCENT))
			{
				// Unter 1 % waere der Anstieg nicht vom Messrauschen zu unterscheiden.
				if (parsed_value < 1) { parsed_value = 1; pump_values_adjusted = true; }
				else if (parsed_value > 50) { parsed_value = 50; pump_values_adjusted = true; }
				*(c.cfg_val.as_uint) = parsed_value;
			}
			else if (c.cfg_key() == FPSTR(CFG_KEY_PUMP_AUTO_MAX_MINUTES))
			{
				if (parsed_value < 1)
				{
					parsed_value = 1;
					pump_values_adjusted = true;
				}
				else if (parsed_value > 60)
				{
					parsed_value = 60;
					pump_values_adjusted = true;
				}
				*(c.cfg_val.as_uint) = parsed_value;
			}
			else if (c.cfg_key() == FPSTR(CFG_KEY_PUMP_AUTO_BURST_MINUTES))
			{
				if (parsed_value < 1)
				{
					parsed_value = 1;
					pump_values_adjusted = true;
				}
				else if (parsed_value > 60)
				{
					parsed_value = 60;
					pump_values_adjusted = true;
				}
				*(c.cfg_val.as_uint) = parsed_value;
			}
			else if (c.cfg_key() == FPSTR(CFG_KEY_PUMP_AUTO_SOAK_MINUTES))
			{
				if (parsed_value < 0)
				{
					parsed_value = 0;
					pump_values_adjusted = true;
				}
				else if (parsed_value > 120)
				{
					parsed_value = 120;
					pump_values_adjusted = true;
				}
				*(c.cfg_val.as_uint) = parsed_value;
			}
			else
			{
				*(c.cfg_val.as_uint) = parsed_value;
			}
			break;
		}
		case Config_Type_Time:
			*(c.cfg_val.as_uint) = server_arg.toInt() * 1000;
			break;
		case Config_Type_Bool:
			*(c.cfg_val.as_bool) = (server_arg == "1");
			break;
		case Config_Type_String:
			strncpy(c.cfg_val.as_str, server_arg.c_str(), c.cfg_len);
			c.cfg_val.as_str[c.cfg_len] = '\0';
			break;
		case Config_Type_Password:
			if (c.cfg_key() == FPSTR(CFG_KEY_SENSEMAP_ACCESS_TOKEN))
			{
				sensemap_schluessel_speichern(server_arg, page_content);
			}
			else if (server_arg.length())
			{
				server_arg.toCharArray(c.cfg_val.as_str, c.cfg_len + 1);
			}
			break;
		}
		yield();
	}

	if (soil_dry_raw > 0 && soil_wet_raw > 0)
	{
		if (soil_dry_raw == soil_wet_raw)
		{
			if (soil_dry_raw > 1)
			{
				soil_wet_raw = soil_dry_raw - 1;
			}
			else
			{
				soil_dry_raw = 2;
				soil_wet_raw = 1;
			}
			soil_values_adjusted = true;
		}
		else if (soil_dry_raw < soil_wet_raw)
		{
			const unsigned int tmp = soil_dry_raw;
			soil_dry_raw = soil_wet_raw;
			soil_wet_raw = tmp;
			soil_values_adjusted = true;
		}
		for (unsigned e = 0; e < sizeof(configShape) / sizeof(configShape[0]); ++e)
		{
			ConfigShapeEntry c;
			memcpy_P(&c, &configShape[e], sizeof(ConfigShapeEntry));
			if (c.cfg_key() == FPSTR(CFG_KEY_SOIL_DRY_RAW_VALUE))
			{
				*(c.cfg_val.as_uint) = soil_dry_raw;
			}
			else if (c.cfg_key() == FPSTR(CFG_KEY_SOIL_WET_RAW_VALUE))
			{
				*(c.cfg_val.as_uint) = soil_wet_raw;
			}
		}
	}

	if (soil_low_submitted && soil_high_submitted && soil_low > soil_high)
	{
		const unsigned int tmp = soil_low;
		soil_low = soil_high;
		soil_high = tmp;
		pump_values_adjusted = true;
		for (unsigned e = 0; e < sizeof(configShape) / sizeof(configShape[0]); ++e)
		{
			ConfigShapeEntry c;
			memcpy_P(&c, &configShape[e], sizeof(ConfigShapeEntry));
			if (c.cfg_key() == FPSTR(CFG_KEY_SOIL_LOW_PERCENTAGE))
			{
				*(c.cfg_val.as_uint) = soil_low;
			}
			else if (c.cfg_key() == FPSTR(CFG_KEY_SOIL_HIGH_PERCENTAGE))
			{
				*(c.cfg_val.as_uint) = soil_high;
			}
		}
	}

	if (soil_zone_2_low_submitted && soil_zone_2_high_submitted && soil_zone_2_low > soil_zone_2_high)
	{
		const unsigned int tmp = soil_zone_2_low;
		soil_zone_2_low = soil_zone_2_high;
		soil_zone_2_high = tmp;
		pump_values_adjusted = true;
		cfg::soil_zone_2_low_percentage = soil_zone_2_low;
		cfg::soil_zone_2_high_percentage = soil_zone_2_high;
	}

	if (cfg::soil_zone_1_sensor_count + cfg::soil_zone_2_sensor_count > MAX_SOIL_SENSOR_COUNT)
	{
		cfg::soil_zone_2_sensor_count = MAX_SOIL_SENSOR_COUNT - cfg::soil_zone_1_sensor_count;
		soil_values_adjusted = true;
	}
	// Belegt der DHT22 oder der DS18B20 den Pin D7, gibt es keinen Bereich 2. Gemeldet
	// wird das nur, wenn die Eingabe tatsaechlich etwas fuer Bereich 2 vorsah - der
	// dauerhafte Hinweis steht ohnehin auf der Seite. Frueher erschien diese Meldung bei
	// jedem Speichern, und mit ihr die allgemeine Korrekturmeldung.
	if (!second_pump_available() && (cfg::soil_zone_2_sensor_count != 0 || cfg::pump_2_manual != 0))
	{
		cfg::soil_zone_2_sensor_count = 0;
		cfg::pump_2_manual = 0;
		page_content += cfg::dht_read
			? F("<p><b>Hinweis:</b> DHT22 verwendet D7. Bereich 2 und Pumpe 2 wurden deaktiviert.</p>")
			: F("<p><b>Hinweis:</b> DS18B20 verwendet D7. Bereich 2 und Pumpe 2 wurden deaktiviert.</p>");
	}

	if (cfg::pump_manual == 0)
	{
		digitalWrite(PUMP_1_PIN, HIGH);
		PUMP_STATE[0] = false;
	}
	else if (cfg::pump_manual == 1)
	{
		digitalWrite(PUMP_1_PIN, LOW);
		PUMP_STATE[0] = true;
		pump_active_since_last_report[0] = true;
	}
	if (second_pump_available() && cfg::pump_2_manual == 0)
	{
		digitalWrite(PUMP_2_PIN, HIGH);
		PUMP_STATE[1] = false;
	}
	else if (second_pump_available() && cfg::pump_2_manual == 1)
	{
		digitalWrite(PUMP_2_PIN, LOW);
		PUMP_STATE[1] = true;
		pump_active_since_last_report[1] = true;
	}

	if (soil_values_adjusted)
	{
		page_content += F("<p><b>Hinweis:</b> Die Einstellungen der Bodenfeuchte wurden auf gültige Werte korrigiert.</p>");
	}
	if (soil_sensor_counts_invalid)
	{
		page_content += F("<p><b>Hinweis:</b> Anzahl Sensoren Bereich 1;Bereich 2 muss das Format x;y oder eine Zahl von 0 bis 8 haben. Die Summe darf maximal 8 sein.</p>");
	}
	if (pump_values_adjusted)
	{
		page_content += F("<p><b>Hinweis:</b> Pumpenparameter wurden auf gültige Werte korrigiert.</p>");
	}

	// Neu gestartet wird nur, wenn sich eine Einstellung geaendert hat, die erst danach
	// wirkt. Im Konfigurationsmodus immer, denn erst der Neustart verlaesst ihn. Den
	// ausdruecklichen Neustart uebernimmt /reset, siehe die Knoepfe oben auf der Seite.
	const bool neustart_noetig = neustart_pruefsumme() != neustart_vorher;
	restart_required = neustart_noetig || wificonfig_loop;
	if (restart_required)
	{
		if (neustart_noetig)
		{
			page_content += F("<p>Geänderte Einstellungen werden erst nach einem Neustart wirksam.</p>");
		}
		page_content += FPSTR(INTL_SENSOR_IS_REBOOTING);
	}
	else
	{
		page_content += F("<p>Die Einstellungen wurden übernommen.</p>");
	}
	// Gesendet wird vom Aufrufer: als Teil der Seite oder als JSON fuer das Skript.
	return restart_required;
}

static void webserver_config()
{
	if (!webserver_request_auth())
	{
		return;
	}

	debug_outln_info(F("ws: config page ..."));

	bool restart_required = false;
	// Uebernehmen per Skript (siehe Seitenende): Antwort als JSON mit der Meldung, ob
	// neu gestartet wird, und den gespeicherten Zahlenwerten - die Firmware korrigiert
	// unplausible Eingaben, und die Seite soll zeigen, was tatsaechlich gilt. Eine
	// vollstaendige Antwort mit Laenge, damit sie vor einem Neustart ganz ankommt.
	if (server.method() == HTTP_POST && server.hasArg(F("ajax")))
	{
		last_page_load = millis();
		String meldung;
		restart_required = webserver_config_send_body_post(meldung);
		meldung.replace(F("\\"), F("\\\\"));
		meldung.replace(F("\""), F("\\\""));
		meldung.replace(F("\n"), F(" "));
		String antwort(F("{\"neustart\":"));
		antwort += restart_required ? F("true") : F("false");
		antwort += F(",\"meldung\":\"");
		antwort += meldung;
		antwort += F("\",\"werte\":{\"soil_sensor_counts\":\"");
		antwort += String(cfg::soil_zone_1_sensor_count) + ';' + String(cfg::soil_zone_2_sensor_count);
		antwort += '"';
		for (unsigned e = 0; e < sizeof(configShape) / sizeof(configShape[0]); ++e)
		{
			ConfigShapeEntry c;
			memcpy_P(&c, &configShape[e], sizeof(ConfigShapeEntry));
			if (c.cfg_type != Config_Type_UInt && c.cfg_type != Config_Type_Time)
			{
				continue;
			}
			antwort += F(",\"");
			antwort += c.cfg_key();
			antwort += F("\":");
			antwort += String(c.cfg_type == Config_Type_Time ? *c.cfg_val.as_uint / 1000 : *c.cfg_val.as_uint);
		}
		antwort += F("}}");
		server.sendHeader(F("Cache-Control"), F("no-store"));
		server.send(200, FPSTR(TXT_CONTENT_TYPE_JSON), antwort);
	}
	else
	{
		server.sendHeader(F("Cache-Control"), F("no-cache, no-store, must-revalidate"));
		server.sendHeader(F("Pragma"), F("no-cache"));
		server.sendHeader(F("Expires"), F("0"));
		// Enable Pagination (Chunked Transfer)
		server.setContentLength(CONTENT_LENGTH_UNKNOWN);

		RESERVE_STRING(page_content, XLARGE_STR);

		start_html_page(page_content, FPSTR(INTL_CONFIGURATION));
		if (wificonfig_loop)
		{ // scan for wlan ssids
			page_content += FPSTR(WEB_CONFIG_SCRIPT);
		}

		if (server.method() == HTTP_GET)
		{
			webserver_config_send_body_get(page_content);
		}
		else
		{
			restart_required = webserver_config_send_body_post(page_content);
		}
		end_html_page(page_content);
	}

	if (server.method() == HTTP_POST)
	{
		display_debug(F("Writing config"), emptyString);
		const bool gespeichert = writeConfig();
		if (gespeichert && restart_required)
		{
			display_debug(F("Writing config"), F("and restarting"));
			// Die Antwort muss den Browser erreichen, bevor das WLAN abschaltet.
			server.client().flush();
			sensor_restart();
		}
		else
		{
			// Geaenderte Sendeziele, Ports und TLS gelten damit sofort.
			createLoggerConfigs();
			if (gespeichert)
			{
				display_debug(F("Config applied"), F("without restart"));
			}
		}
	}
}

static void sensor_restart()
{
#if defined(ESP8266)
	WiFi.disconnect();
	WiFi.mode(WIFI_OFF);
	delay(100);
#endif

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"

	SPIFFS.end();

#pragma GCC diagnostic pop

	if (cfg::npm_read)
	{
		serialNPM.end();
	}
	else
	{
		serialSDS.end();
	}
	debug_outln_info(F("Restart."));
	delay(500);
	ESP.restart();
	// should not be reached
	while (true)
	{
		yield();
	}
}

/*****************************************************************
 * Webserver wifi: show available wifi networks                  *
 *****************************************************************/
static void webserver_wifi()
{
	String page_content;

	debug_outln_info(F("wifi networks found: "), String(count_wifiInfo));
	if (count_wifiInfo == 0)
	{
		page_content += FPSTR(BR_TAG);
		page_content += FPSTR(INTL_NO_NETWORKS);
		page_content += FPSTR(BR_TAG);
	}
	else
	{
		std::unique_ptr<int[]> indices(new int[count_wifiInfo]);
		debug_outln_info(F("ws: wifi ..."));
		for (unsigned i = 0; i < count_wifiInfo; ++i)
		{
			indices[i] = i;
		}
		for (unsigned i = 0; i < count_wifiInfo; i++)
		{
			for (unsigned j = i + 1; j < count_wifiInfo; j++)
			{
				if (wifiInfo[indices[j]].RSSI > wifiInfo[indices[i]].RSSI)
				{
					std::swap(indices[i], indices[j]);
				}
			}
		}
		int duplicateSsids = 0;
		for (int i = 0; i < count_wifiInfo; i++)
		{
			if (indices[i] == -1)
			{
				continue;
			}
			for (int j = i + 1; j < count_wifiInfo; j++)
			{
				if (strncmp(wifiInfo[indices[i]].ssid, wifiInfo[indices[j]].ssid, sizeof(wifiInfo[0].ssid)) == 0)
				{
					indices[j] = -1; // set dup aps to index -1
					++duplicateSsids;
				}
			}
		}

		page_content += FPSTR(INTL_NETWORKS_FOUND);
		page_content += String(count_wifiInfo - duplicateSsids);
		page_content += FPSTR(BR_TAG);
		page_content += FPSTR(BR_TAG);
		page_content += FPSTR(TABLE_TAG_OPEN);
		//if (n > 30) n=30;
		for (int i = 0; i < count_wifiInfo; ++i)
		{
			if (indices[i] == -1
#if defined(ESP8266)
				|| wifiInfo[indices[i]].isHidden
#endif
			)
			{
				continue;
			}
			// Print SSID and RSSI for each network found
#if defined(ESP8266)
			page_content += wlan_ssid_to_table_row(wifiInfo[indices[i]].ssid, ((wifiInfo[indices[i]].encryptionType == ENC_TYPE_NONE) ? " " : u8"🔒"), wifiInfo[indices[i]].RSSI);
#endif
#if defined(ESP32)
			page_content += wlan_ssid_to_table_row(wifiInfo[indices[i]].ssid, ((wifiInfo[indices[i]].encryptionType == WIFI_AUTH_OPEN) ? " " : u8"🔒"), wifiInfo[indices[i]].RSSI);
#endif
		}
		page_content += FPSTR(TABLE_TAG_CLOSE_BR);
		page_content += FPSTR(BR_TAG);
	}
	server.send(200, FPSTR(TXT_CONTENT_TYPE_TEXT_HTML), page_content);
}

/*****************************************************************
 * Webserver root: show latest values                            *
 *****************************************************************/
static void webserver_values()
{
	if (WiFi.status() != WL_CONNECTED)
	{
		sendHttpRedirect();
		return;
	}

	// Teilabruf fuer die automatische Aktualisierung, siehe das Skript am Seitenende:
	// nur der Bereich mit den Werten, ohne Kopf und Fuss der Seite.
	const bool nur_werte = server.hasArg(F("nur_werte"));
	RESERVE_STRING(page_content, XLARGE_STR);
	if (nur_werte)
	{
		server.sendHeader(F("Cache-Control"), F("no-store"));
		server.setContentLength(CONTENT_LENGTH_UNKNOWN);
		server.send(200, FPSTR(TXT_CONTENT_TYPE_TEXT_HTML), emptyString);
	}
	else
	{
		start_html_page(page_content, FPSTR(INTL_CURRENT_DATA));
		page_content += F("<div id='werte'>");
	}
	const String unit_Deg("°");
	const String unit_P("hPa");
	const String unit_T("°C");
	const String unit_CO2("ppm");
	const String unit_NC();
	const String unit_LA(F("dB(A)"));
	float dew_point_temp;

	const int signal_quality = calcWiFiSignalQuality(last_signal_strength);
	// Nur beim Aufruf der Seite protokollieren. Die automatische Aktualisierung ruft
	// alle paar Sekunden ab und wuerde das Protokoll sonst mit dieser Zeile fuellen.
	if (!nur_werte)
	{
		debug_outln_info(F("ws: values ..."));
	}
	if (!count_sends)
	{
		page_content += F("<b style='color:red'>");
		add_warning_first_cycle(page_content);
		page_content += FPSTR(WEB_B_BR_BR);
	}
	else
	{
		add_age_last_values(page_content);
	}

	// Hervorgehoben wird, worauf es beim Ablesen ankommt: die Feinstaubwerte und die
	// Mittelwerte von Temperatur, Luftdruck, Bodenfeuchte und Aussenluftfeuchte. Als
	// Aussenluftfeuchte gilt die Kombi-Zeile aus beiden Sensoren; fehlt sie, das
	// Feuchtemittel des einzelnen Sensors (siehe beim DHT22/BME280-Block).
	auto add_table_pm_value = [&page_content](const __FlashStringHelper *sensor, const __FlashStringHelper *param, const float &value)
	{
		add_table_row_from_value(page_content, sensor, param,
			String(F("<b>")) + check_display_value(value, -1, 1, 0) + F("</b>"), F("<b>µg/m³</b>"));
	};

	auto add_table_nc_value = [&page_content](const __FlashStringHelper *sensor, const __FlashStringHelper *param, const float value)
	{
		add_table_row_from_value(page_content, sensor, param, check_display_value(value, -1, 1, 0), F("#/cm³"));
	};

	auto add_table_t_value = [&page_content](const __FlashStringHelper *sensor, const __FlashStringHelper *param, const float value)
	{
		add_table_row_from_value(page_content, sensor, param, check_display_value(value, -128, 1, 0), "°C");
	};

	auto add_table_h_value = [&page_content](const __FlashStringHelper *sensor, const __FlashStringHelper *param, const float value)
	{
		add_table_row_from_value(page_content, sensor, param, check_display_value(value, -1, 1, 0), "%");
	};

	auto add_table_value = [&page_content](const __FlashStringHelper *sensor, const __FlashStringHelper *param, const String &value, const String &unit)
	{
		add_table_row_from_value(page_content, sensor, param, value, unit);
	};

	// Einzelmessung und Mittelwert nebeneinander, wie bei der Bodenfeuchte. Der Zaehler
	// nennt, auf wie vielen Messungen das Mittel beruht; gesendet wird das Mittel.
	auto add_table_mean_value = [&page_content](const String &sensor, const __FlashStringHelper *param,
		const float einzel, const float mittel, const uint8_t n, const unsigned decimals,
		const float sentinel, const String &unit, const bool mittel_fett)
	{
		String name(param);
		name += F(" (");
		name += String(n);
		name += F("/");
		name += String(averaging_count());
		name += F(")");
		if (n == 0 || einzel <= sentinel)
		{
			add_table_row_from_value(page_content, sensor, name, F("-"), unit);
			return;
		}
		// Messwert und Mittel nebeneinander. Die Einheit steht bei beiden, damit jede
		// Angabe fuer sich lesbar ist - die Einheitenspalte bleibt deshalb leer.
		String wert(einzel, decimals);
		wert += ' ';
		wert += unit;
		wert += F(" - Av: ");
		if (mittel_fett)
		{
			wert += F("<b>");
		}
		wert += String(mittel, decimals);
		wert += ' ';
		wert += unit;
		if (mittel_fett)
		{
			wert += F("</b>");
		}
		add_table_row_from_value(page_content, sensor, name, wert, emptyString);
	};

	server.sendContent(page_content);
	page_content = F("<table cellspacing='0' cellpadding='5' class='v'>\n"
					 "<thead><tr><th style='text-align:left'>" INTL_SENSOR "</th>"
					 "<th style='text-align:left'>" INTL_PARAMETER "</th>"
					 "<th style='text-align:right'>" INTL_VALUE "</th></tr></thead>");
	// Zeitstempel als erste Zeile: Die Seite wird oft stehen gelassen und spaeter
	// wieder angesehen, dann ist ohne Datum und Uhrzeit nicht erkennbar, wie alt die
	// Werte darunter sind.
	add_table_value(F("Zeit"), F("Datum und Uhrzeit"), timeStampString(), emptyString);
	if (cfg::ppd_read)
	{
		add_table_value(FPSTR(SENSORS_PPD42NS), FPSTR(WEB_PM1), check_display_value(last_value_PPD_P1, -1, 1, 0), FPSTR(INTL_PARTICLES_PER_LITER));
		add_table_value(FPSTR(SENSORS_PPD42NS), FPSTR(WEB_PM25), check_display_value(last_value_PPD_P2, -1, 1, 0), FPSTR(INTL_PARTICLES_PER_LITER));
		page_content += FPSTR(EMPTY_ROW);
	}
	if (cfg::sds_read)
	{
		add_table_pm_value(FPSTR(SENSORS_SDS011), FPSTR(WEB_PM25), last_value_SDS_P2);
		add_table_pm_value(FPSTR(SENSORS_SDS011), FPSTR(WEB_PM10), last_value_SDS_P1);
		page_content += FPSTR(EMPTY_ROW);
	}
	if (cfg::pms_read)
	{
		add_table_pm_value(FPSTR(SENSORS_PMSx003), FPSTR(WEB_PM1), last_value_PMS_P0);
		add_table_pm_value(FPSTR(SENSORS_PMSx003), FPSTR(WEB_PM25), last_value_PMS_P2);
		add_table_pm_value(FPSTR(SENSORS_PMSx003), FPSTR(WEB_PM10), last_value_PMS_P1);
		page_content += FPSTR(EMPTY_ROW);
	}
	if (cfg::hpm_read)
	{
		add_table_pm_value(FPSTR(SENSORS_HPM), FPSTR(WEB_PM25), last_value_HPM_P2);
		add_table_pm_value(FPSTR(SENSORS_HPM), FPSTR(WEB_PM10), last_value_HPM_P1);
		page_content += FPSTR(EMPTY_ROW);
	}
	if (cfg::npm_read)
	{
		add_table_pm_value(FPSTR(SENSORS_NPM), FPSTR(WEB_PM1), last_value_NPM_P0);
		add_table_pm_value(FPSTR(SENSORS_NPM), FPSTR(WEB_PM25), last_value_NPM_P2);
		add_table_pm_value(FPSTR(SENSORS_NPM), FPSTR(WEB_PM10), last_value_NPM_P1);
		add_table_nc_value(FPSTR(SENSORS_NPM), FPSTR(WEB_NC1k0), last_value_NPM_N1);
		add_table_nc_value(FPSTR(SENSORS_NPM), FPSTR(WEB_NC2k5), last_value_NPM_N25);
		add_table_nc_value(FPSTR(SENSORS_NPM), FPSTR(WEB_NC10), last_value_NPM_N10);
		page_content += FPSTR(EMPTY_ROW);
	}
	if (cfg::ips_read)
	{
		add_table_pm_value(FPSTR(SENSORS_IPS), FPSTR(WEB_PM01), last_value_IPS_P01);
		add_table_pm_value(FPSTR(SENSORS_IPS), FPSTR(WEB_PM03), last_value_IPS_P03);
		add_table_pm_value(FPSTR(SENSORS_IPS), FPSTR(WEB_PM05), last_value_IPS_P05);
		add_table_pm_value(FPSTR(SENSORS_IPS), FPSTR(WEB_PM1), last_value_IPS_P0);
		add_table_pm_value(FPSTR(SENSORS_IPS), FPSTR(WEB_PM25), last_value_IPS_P2);
		add_table_pm_value(FPSTR(SENSORS_IPS), FPSTR(WEB_PM5), last_value_IPS_P5);
		add_table_pm_value(FPSTR(SENSORS_IPS), FPSTR(WEB_PM10), last_value_IPS_P1);
		add_table_nc_value(FPSTR(SENSORS_IPS), FPSTR(WEB_NC0k1), last_value_IPS_N01);
		add_table_nc_value(FPSTR(SENSORS_IPS), FPSTR(WEB_NC0k3), last_value_IPS_N03);
		add_table_nc_value(FPSTR(SENSORS_IPS), FPSTR(WEB_NC0k5), last_value_IPS_N05);	
		add_table_nc_value(FPSTR(SENSORS_IPS), FPSTR(WEB_NC1k0), last_value_IPS_N1);
		add_table_nc_value(FPSTR(SENSORS_IPS), FPSTR(WEB_NC2k5), last_value_IPS_N25);
		add_table_nc_value(FPSTR(SENSORS_IPS), FPSTR(WEB_NC5k0), last_value_IPS_N5);
		add_table_nc_value(FPSTR(SENSORS_IPS), FPSTR(WEB_NC10), last_value_IPS_N10);
		page_content += FPSTR(EMPTY_ROW);
	}
	if (cfg::sps30_read)
	{
		add_table_pm_value(FPSTR(SENSORS_SPS30), FPSTR(WEB_PM1), last_value_SPS30_P0);
		add_table_pm_value(FPSTR(SENSORS_SPS30), FPSTR(WEB_PM25), last_value_SPS30_P2);
		add_table_pm_value(FPSTR(SENSORS_SPS30), FPSTR(WEB_PM4), last_value_SPS30_P4);
		add_table_pm_value(FPSTR(SENSORS_SPS30), FPSTR(WEB_PM10), last_value_SPS30_P1);
		add_table_nc_value(FPSTR(SENSORS_SPS30), FPSTR(WEB_NC0k5), last_value_SPS30_N05);
		add_table_nc_value(FPSTR(SENSORS_SPS30), FPSTR(WEB_NC1k0), last_value_SPS30_N1);
		add_table_nc_value(FPSTR(SENSORS_SPS30), FPSTR(WEB_NC2k5), last_value_SPS30_N25);
		add_table_nc_value(FPSTR(SENSORS_SPS30), FPSTR(WEB_NC4k0), last_value_SPS30_N4);
		add_table_nc_value(FPSTR(SENSORS_SPS30), FPSTR(WEB_NC10), last_value_SPS30_N10);
		add_table_value(FPSTR(SENSORS_SPS30), FPSTR(WEB_TPS), check_display_value(last_value_SPS30_TS, -1, 1, 0), "µm");
		page_content += FPSTR(EMPTY_ROW);
	}
	if (cfg::soil_read)
	{
		const uint8_t zone_1_sensor_count = min(cfg::soil_zone_1_sensor_count, unsigned(MAX_SOIL_SENSOR_COUNT));
		const uint8_t zone_2_sensor_count = min(cfg::soil_zone_2_sensor_count, unsigned(MAX_SOIL_SENSOR_COUNT - zone_1_sensor_count));

		for (uint8_t sensor_index = 0; sensor_index < zone_1_sensor_count + zone_2_sensor_count; ++sensor_index)
		{
			const uint8_t zone = sensor_index < zone_1_sensor_count ? 1 : 2;
			const uint8_t sensor_in_zone = (zone == 1 ? sensor_index : sensor_index - zone_1_sensor_count) + 1;
			const String sensor_name = String(FPSTR(SENSORS_SOIL)) + F(" ") + String(sensor_in_zone) + F(", Ber. ") + String(zone);
			// Stand des laufenden Messzyklus. n zaehlt jede Messung mit, auch eine
			// verworfene - nur so ist einem Sensor ausserhalb des Kalibrierbereichs
			// anzusehen, dass ueberhaupt gemessen wird. Bei der eingestellten Zahl ist der
			// Zyklus voll, die naechste Messung beginnt wieder bei 1.
			// Die Klammer bleibt zunaechst offen: Weicht die Zahl der gueltigen Werte vom
			// Zyklusstand ab, wird sie unten ergaenzt.
			// Bis zur ersten Messung des neuen Zyklus gilt der Stand des vorigen, siehe
			// vorperiode_merken(). Einzelwert, Rohwert und Bereichspruefung brauchen keine
			// Kopie: Sie stammen von der letzten Messung und werden nicht geleert.
			const bool zyklus_laufend = soil_cycle_pos[sensor_index] > 0;
			const uint8_t zyklus_pos =
				zyklus_laufend ? soil_cycle_pos[sensor_index] : vorzyklus_soil_pos[sensor_index];
			const uint8_t zyklus_gueltig =
				zyklus_laufend ? soil_history_count[sensor_index] : vorzyklus_soil_gueltig[sensor_index];
			String param_name = String(F("Bodenfeuchte ("));
			param_name += String(zyklus_pos);
			param_name += F("/");
			param_name += String(averaging_count());
			if (soil_raw_value_out_of_range[sensor_index])
			{
				// Gerade hier ist der Rohwert die entscheidende Information: Er zeigt, in
				// welche Richtung der Kalibrierbereich angepasst werden muss. Ohne ihn liesse
				// sich ein zu eng gesetzter Bereich nicht von einem defekten Sensor trennen.
				// Die Richtung bezieht sich auf die Bodenfeuchte, um die es in der Zeile
				// geht: Ueber der Trocken-Grenze ist der Boden trockener als kalibriert,
				// unter der Nass-Grenze feuchter.
				const bool zu_trocken = last_value_SOIL_RAW[sensor_index] > int(cfg::soil_dry_raw_value);
				add_table_row_from_value(page_content, sensor_name, param_name + F(")"),
					String(F("[roh ")) + String(last_value_SOIL_RAW[sensor_index]) +
					F(" - gültig: ") + String(cfg::soil_wet_raw_value) + F("..") +
					String(cfg::soil_dry_raw_value) + F("] ") +
					(zu_trocken ? F("zu gering") : F("zu hoch")), emptyString);
				continue;
			}
			// Der zuletzt gemessene Wert steht vorn, der Mittelwert des Zyklus dahinter.
			// fetchSensorSoil() laeuft alle 10 s und damit unabhaengig vom Sendeintervall;
			// so laesst sich die Bodenfeuchte auch waehrend einer Handbewaesserung
			// verfolgen. Zuvor wurde nur der Mittelwert ueber die letzten Messungen
			// angezeigt, der direkt nach dem Start leer ist und dann 0,0 % vortaeuschte.
			// Am Zyklusstand erkannt, nicht an der Zahl gueltiger Werte: Ein Sensor, dessen
			// Messungen saemtlich verworfen wurden, hat durchaus gemessen - der Fall ist
			// oben bereits abgehandelt.
			if (zyklus_pos == 0)
			{
				add_table_row_from_value(page_content, sensor_name, param_name + F(")"),
					F("noch keine Messung"), emptyString);
				continue;
			}
			// Wurden im laufenden Zyklus Messungen verworfen, beruhen Mittelwert und
			// Streuung auf weniger Werten, als n nennt. Ohne diesen Zusatz laese sich
			// n=6/6 als Mittel aus sechs Messungen - es waeren aber weniger.
			if (zyklus_gueltig < zyklus_pos)
			{
				param_name += F(", ");
				param_name += String(zyklus_gueltig);
				param_name += F(" gültig");
			}
			param_name += F(")");
			float mean, stddev;
			if (zyklus_laufend)
			{
				soil_history_stats(sensor_index, mean, stddev);
			}
			else
			{
				mean = vorzyklus_soil_mittel[sensor_index];
				stddev = vorzyklus_soil_streuung[sensor_index];
			}
			// Das Prozentzeichen gehoert hinter die Klammer, denn es gilt fuer Messwert,
			// Mittel und Streuung gleichermassen - nicht fuer den ADC-Rohwert. Der steht
			// deshalb abgesetzt in eckigen Klammern davor, wie alle Zusaetze in der
			// Wertespalte: So enden die Werte untereinander buendig am rechten Rand.
			String soil_text(F("[roh "));
			soil_text += String(last_value_SOIL_RAW[sensor_index]);
			soil_text += F("] ");
			soil_text += String(last_value_SOIL_S[sensor_index], 1);
			soil_text += F("&nbsp;% - Av: <b>");
			soil_text += String(mean, 1);
			// Aus einer einzelnen Messung laesst sich keine Streuung bilden - sie waere
			// per Konstruktion 0,0 und taeuschte eine Genauigkeit vor, die nicht belegt
			// ist. Sie erscheint deshalb erst ab der zweiten Messung des Blocks.
			if (zyklus_gueltig >= 2)
			{
				soil_text += F(" &plusmn; ");
				soil_text += String(stddev, 1);
			}
			soil_text += F("&nbsp;%</b>");
			add_table_row_from_value(page_content, sensor_name, param_name, soil_text, emptyString);
		}

		auto add_pump_row = [&](const uint8_t zone, const uint8_t pump_index, const unsigned pump_manual)
		{
			const String sensor_name = String(F("Pumpe Ber. ")) + String(zone);
			// Drei Betriebsarten, drei Bezeichnungen. Zuvor stand bei der abgeschalteten
			// Pumpe ebenfalls "Manuell" - das las sich wie ein wartender Handbetrieb,
			// obwohl die Pumpe dauerhaft gesperrt ist.
			String param;
			if (pump_manual == 2)
			{
				param = String(F("auto (")) + String(current_automatic_pump_runtime_24h(pump_index) / 1000) + F(" s/24h)");
			}
			else if (pump_manual == 1)
			{
				param = F("Handbetrieb");
			}
			else
			{
				param = F("Abgeschaltet");
			}
			// pump_reason_text() liefert "Zustand (Grund)", so steht es im Protokoll. Hier
			// steht der Grund in eckigen Klammern davor und der Zustand am rechten Rand,
			// damit die Zustaende untereinander buendig stehen; eine Warnung kommt ganz
			// nach vorn. Das Schaltwort "aus" bzw. "an" ist fett. Der Grund kann "<"
			// enthalten ("<Schwelle von ..."), das fuer HTML maskiert werden muss -
			// sonst laese der Browser es als Beginn eines Tags und verschluckte den Rest.
			const String text = pump_reason_text(pump_index);
			const int wortende = text.indexOf(' ');
			const String wort = wortende < 0 ? text : text.substring(0, wortende);
			String grund = wortende < 0 ? String() : text.substring(wortende + 1);
			if (grund.startsWith("(") && grund.endsWith(")"))
			{
				grund = grund.substring(1, grund.length() - 1);
			}
			grund.replace("<", "&lt;");
			String status = pump_effect_warnung(pump_index);
			if (status.length())
			{
				status += F(" | ");
			}
			if (grund.length())
			{
				status += '[';
				status += grund;
				status += F("] ");
			}
			if (wort == "aus" || wort == "an")
			{
				status += F("<b>");
				status += wort;
				status += F("</b>");
			}
			else
			{
				status += wort;
			}
			add_table_row_from_value(page_content, sensor_name, param, status, emptyString);
		};

		add_pump_row(1, 0, cfg::pump_manual);
		if (zone_2_sensor_count > 0)
		{
			add_pump_row(2, 1, cfg::pump_2_manual);
		}
		page_content += FPSTR(EMPTY_ROW);
	}
	// DHT22 und BMP/BME280 als ein Block: erst beide Temperaturen, dann beide
	// Luftfeuchten, danach die Druckwerte des BMP/BME280. So stehen gleiche Groessen
	// untereinander. Bis zur ersten Messung der neuen Periode gilt jeweils der Stand
	// der vorigen, siehe vorperiode_merken(); die abgeleiteten Zeilen rechnen mit
	// demselben Stand, damit alle Angaben aus derselben Periode stammen.
	if (cfg::dht_read || cfg::bmx280_read)
	{
		const MittelStand dht_stand = avg_n_DHT > 0 ? MittelStand::laufend_dht22() : vorperiode_DHT;
		const bool bmx_laufend = avg_n_BMX280 > 0;
		const MittelStand bmx_stand = bmx_laufend ? MittelStand::laufend_bmx280() : vorperiode_BMX280;
		const bool bme_feuchte = cfg::bmx280_read && bmx280.sensorID() == BME280_SENSOR_ID;
		const char *const sensor_name = bme_feuchte ? SENSORS_BME280 : SENSORS_BMP280;
		const String dht_name(FPSTR(SENSORS_DHT22));
		const String bmx_name(FPSTR(sensor_name));

		// Die Kombi-Zeile (siehe aussenfeuchte()) erscheint nur, wenn der Wert
		// tatsaechlich aus beiden Sensoren gebildet wurde. Sonst entfaellt sie, und fett
		// steht das Feuchtemittel des Sensors, dessen Wert als Aussenluftfeuchte gilt:
		// der BME280, wenn er Feuchte misst, sonst der DHT22. Das entspricht dem, was
		// als outdoor_humidity hinausgeht.
		bool kombiniert = false;
		float rh_aussen = -1.0f;
		if (cfg::bmx280_read)
		{
			kombiniert = vorperiode_aussenfeuchte_korrigiert;
			rh_aussen = bmx_laufend ? aussenfeuchte(kombiniert) : vorperiode_aussenfeuchte;
		}
		const bool kombi_zeile = rh_aussen >= 0.0f && kombiniert;

		if (cfg::dht_read)
		{
			add_table_mean_value(dht_name, FPSTR(INTL_TEMPERATURE),
				dht_stand.einzel_T, dht_stand.mittel_T, dht_stand.n, 1, -128.0f, unit_T, true);
		}
		if (cfg::bmx280_read)
		{
			add_table_mean_value(bmx_name, FPSTR(INTL_TEMPERATURE),
				bmx_stand.einzel_T, bmx_stand.mittel_T, bmx_stand.n, 1, -128.0f, unit_T, true);
		}
		if (cfg::dht_read)
		{
			add_table_mean_value(dht_name, FPSTR(INTL_HUMIDITY),
				dht_stand.einzel_H, dht_stand.mittel_H, dht_stand.n, 1, -1.0f, "%", !kombi_zeile && !bme_feuchte);
		}
		if (bme_feuchte)
		{
			add_table_mean_value(bmx_name, FPSTR(INTL_HUMIDITY),
				bmx_stand.einzel_H, bmx_stand.mittel_H, bmx_stand.n, 1, -1.0f, "%", !kombi_zeile);
		}
		if (kombi_zeile)
		{
			add_table_value(F("Kombi"), F("rel. Luftfeuchte (h@BME280, T@DHT22)"),
				String(F("Av: <b>")) + String(rh_aussen, 1) + F("&nbsp;%</b>"), emptyString);
		}
		if (cfg::bmx280_read)
		{
			add_table_mean_value(bmx_name, FPSTR(INTL_PRESSURE),
				bmx_stand.einzel_P / 100.0f, bmx_stand.mittel_P / 100.0f, bmx_stand.n, 2, -0.01f, unit_P, true);
			add_table_value(FPSTR(sensor_name), FPSTR(INTL_PRESSURE_AT_SEALEVEL), bmx_stand.mittel_P != -1.0f ? String(pressure_at_sealevel(bmx_stand.mittel_T, bmx_stand.mittel_P / 100.0f), 2) : "-", unit_P);
			if (bme_feuchte)
			{
				dew_point_temp = dew_point(bmx_stand.mittel_T, bmx_stand.mittel_H);
				add_table_value(FPSTR(sensor_name), FPSTR(INTL_DEW_POINT), isnan(dew_point_temp) ? "-" : String(dew_point_temp, 1), unit_T);
			}
		}
		page_content += FPSTR(EMPTY_ROW);
	}
	if (cfg::htu21d_read)
	{
		add_table_t_value(FPSTR(SENSORS_HTU21D), FPSTR(INTL_TEMPERATURE), last_value_HTU21D_T);
		add_table_h_value(FPSTR(SENSORS_HTU21D), FPSTR(INTL_HUMIDITY), last_value_HTU21D_H);
		dew_point_temp = dew_point(last_value_HTU21D_T, last_value_HTU21D_H);
		add_table_value(FPSTR(SENSORS_HTU21D), FPSTR(INTL_DEW_POINT), isnan(dew_point_temp) ? "-" : String(dew_point_temp, 1), unit_T);
		page_content += FPSTR(EMPTY_ROW);
	}
	if (cfg::bmp_read)
	{
		add_table_t_value(FPSTR(SENSORS_BMP180), FPSTR(INTL_TEMPERATURE), last_value_BMP_T);
		add_table_value(FPSTR(SENSORS_BMP180), FPSTR(INTL_PRESSURE), check_display_value(last_value_BMP_P / 100.0f, (-1 / 100.0f), 2, 0), unit_P);
		add_table_value(FPSTR(SENSORS_BMP180), FPSTR(INTL_PRESSURE_AT_SEALEVEL), last_value_BMP_P != -1.0f ? String(pressure_at_sealevel(last_value_BMP_T, last_value_BMP_P / 100.0f), 2) : "-", unit_P);
		page_content += FPSTR(EMPTY_ROW);
	}
	if (cfg::sht3x_read)
	{
		add_table_t_value(FPSTR(SENSORS_SHT3X), FPSTR(INTL_TEMPERATURE), last_value_SHT3X_T);
		add_table_h_value(FPSTR(SENSORS_SHT3X), FPSTR(INTL_HUMIDITY), last_value_SHT3X_H);
		dew_point_temp = dew_point(last_value_SHT3X_T, last_value_SHT3X_H);
		add_table_value(FPSTR(SENSORS_SHT3X), FPSTR(INTL_DEW_POINT), isnan(dew_point_temp) ? "-" : String(dew_point_temp, 1), unit_T);
		page_content += FPSTR(EMPTY_ROW);
	}
	if (cfg::scd30_read)
	{
		add_table_t_value(FPSTR(SENSORS_SCD30), FPSTR(INTL_TEMPERATURE), last_value_SCD30_T);
		add_table_h_value(FPSTR(SENSORS_SCD30), FPSTR(INTL_HUMIDITY), last_value_SCD30_H);
		add_table_value(FPSTR(SENSORS_SCD30), FPSTR(INTL_CO2_PPM), check_display_value(last_value_SCD30_CO2, 0, 0, 0), unit_CO2);
		dew_point_temp = dew_point(last_value_SCD30_T, last_value_SCD30_H);
		add_table_value(FPSTR(SENSORS_SCD30), FPSTR(INTL_DEW_POINT), isnan(dew_point_temp) ? "-" : String(dew_point_temp, 1), unit_T);
		page_content += FPSTR(EMPTY_ROW);
	}
	if (cfg::ds18b20_read)
	{
		add_table_t_value(FPSTR(SENSORS_DS18B20), FPSTR(INTL_TEMPERATURE), last_value_DS18B20_T);
		page_content += FPSTR(EMPTY_ROW);
	}
	if (cfg::dnms_read)
	{
		add_table_value(FPSTR(SENSORS_DNMS), FPSTR(INTL_LEQ_A), check_display_value(last_value_dnms_laeq, -1, 1, 0), unit_LA);
		add_table_value(FPSTR(SENSORS_DNMS), FPSTR(INTL_LA_MIN), check_display_value(last_value_dnms_la_min, -1, 1, 0), unit_LA);
		add_table_value(FPSTR(SENSORS_DNMS), FPSTR(INTL_LA_MAX), check_display_value(last_value_dnms_la_max, -1, 1, 0), unit_LA);
		page_content += FPSTR(EMPTY_ROW);
	}
	if (cfg::gps_read)
	{
		add_table_value(FPSTR(WEB_GPS), FPSTR(INTL_LATITUDE), check_display_value(last_value_GPS_lat, -200.0, 6, 0), unit_Deg);
		add_table_value(FPSTR(WEB_GPS), FPSTR(INTL_LONGITUDE), check_display_value(last_value_GPS_lon, -200.0, 6, 0), unit_Deg);
		add_table_value(FPSTR(WEB_GPS), FPSTR(INTL_ALTITUDE), check_display_value(last_value_GPS_alt, -1000.0, 2, 0), "m");
		add_table_value(FPSTR(WEB_GPS), FPSTR(INTL_TIME_UTC), last_value_GPS_timestamp, emptyString);
		page_content += FPSTR(EMPTY_ROW);
	}

	server.sendContent(page_content);
	page_content = emptyString;

	add_table_value(F("WiFi"), FPSTR(INTL_SIGNAL_STRENGTH), String(last_signal_strength), "dBm");
	add_table_value(F("WiFi"), FPSTR(INTL_SIGNAL_QUALITY), String(signal_quality), "%");

	page_content += FPSTR(TABLE_TAG_CLOSE_BR);
	page_content += FPSTR(BR_TAG);
	if (nur_werte)
	{
		server.sendContent(page_content);
		return;
	}
	page_content += F("</div>");
	// Die Werte erneuern sich alle 5 s ohne Neuladen der Seite. Schlaegt ein Abruf
	// fehl, etwa waehrend eines Neustarts, bleibt der bisherige Stand stehen; die Zeile
	// mit Datum und Uhrzeit zeigt dann, wie alt er ist. Ein unvollstaendig geladener
	// Bereich wird verworfen, erkennbar am fehlenden Tabellenende. Ein Tab im
	// Hintergrund fragt nicht ab, damit das Geraet keine Seiten fuer niemanden erzeugt;
	// wird er wieder sichtbar, folgt sofort ein Abruf.
	page_content += F("<script>"
					  "(function(){"
					  "var b=0;"
					  "function laden(){"
					  "if(b||document.hidden)return;"
					  "b=1;"
					  "var c=window.AbortController?new AbortController():null;"
					  "var z=setTimeout(function(){if(c)c.abort();},8000);"
					  "fetch('/values?nur_werte=1',{cache:'no-store',signal:c?c.signal:undefined})"
					  ".then(function(r){if(!r.ok||r.redirected)throw r.status;return r.text();})"
					  ".then(function(t){if(t.indexOf('</table>')<0)throw 'unvollstaendig';"
					  "document.getElementById('werte').innerHTML=t;})"
					  ".catch(function(e){console.log(e);})"
					  ".then(function(){clearTimeout(z);b=0;});"
					  "}"
					  "setInterval(laden,5000);"
					  "document.addEventListener('visibilitychange',laden);"
					  "})();"
					  "</script>");
	end_html_page(page_content);
}

/*****************************************************************
 * Webserver root: show device status
 *****************************************************************/
static void webserver_status()
{
	if (WiFi.status() != WL_CONNECTED)
	{
		sendHttpRedirect();
		return;
	}

	RESERVE_STRING(page_content, XLARGE_STR);
	start_html_page(page_content, FPSTR(INTL_DEVICE_STATUS));

	debug_outln_info(F("ws: status ..."));
	server.sendContent(page_content);
	page_content = F("<table cellspacing='0' cellpadding='5' class='v'>\n"
					 "<thead><tr><th> " INTL_PARAMETER "</th><th>" INTL_VALUE "</th></tr></thead>");
	String versionHtml(SOFTWARE_VERSION);
	versionHtml += F("/ST:");
	versionHtml += String(!airrohr_selftest_failed);
	versionHtml += '/';
#if defined(ESP8266)
	versionHtml += ESP.getFullVersion();
#endif
	versionHtml.replace("/", FPSTR(BR_TAG));
	add_table_row_from_value(page_content, FPSTR(INTL_FIRMWARE), versionHtml);
	add_table_row_from_value(page_content, F("Free Memory"), String(ESP.getFreeHeap()));
	// Fuellstand des Konfigurationspuffers - siehe writeConfig(). Steigt der Wert in
	// die Naehe der Kapazitaet, gehen beim naechsten Speichern Einstellungen verloren.
	{
		String konfig(config_json_used);
		konfig += F(" / ");
		konfig += String(CONFIG_JSON_BUFFER_SIZE);
		konfig += F(" B (");
		konfig += String(config_json_used * 100 / CONFIG_JSON_BUFFER_SIZE);
		konfig += F(" %)");
		add_table_row_from_value(page_content, F("Konfigurationspuffer"), konfig);
	}
#if defined(ESP8266)
	add_table_row_from_value(page_content, F("Heap Fragmentation"), String(ESP.getHeapFragmentation()), "%");
#endif
	if (cfg::auto_update)
	{
		add_table_row_from_value(page_content, F("Last OTA"), delayToString(millis() - last_update_attempt));
	}
#if defined(ESP8266)
	add_table_row_from_value(page_content, F("NTP Sync"), String(sntp_time_set));
	StreamString ntpinfo;

	for (unsigned i = 0; i < SNTP_MAX_SERVERS; i++)
	{
		const ip_addr_t *sntp = sntp_getserver(i);
		if (sntp && !ip_addr_isany(sntp))
		{
			const char *name = sntp_getservername(i);
			if (!ntpinfo.isEmpty())
			{
				ntpinfo.print(FPSTR(BR_TAG));
			}
			ntpinfo.printf_P(PSTR("%s (%s)"), IPAddress(*sntp).toString().c_str(), name ? name : "?");
			ntpinfo.printf_P(PSTR(" reachable: %s"), sntp_getreachability(i) ? "Yes" : "No");
		}
	}
	add_table_row_from_value(page_content, F("NTP Info"), ntpinfo);
#endif

	time_t now = time(nullptr);
	add_table_row_from_value(page_content, FPSTR(INTL_TIME_UTC), ctime(&now));
	// Ortszeit zusaetzlich, weil sich Beobachtungen am Geraet nach der Uhr an der Wand
	// richten und nicht nach UTC. Die UTC-Zeile daruber bleibt unberuehrt.
	add_table_row_from_value(page_content, F("Zeit (Ortszeit)"), timeStampString());
	add_table_row_from_value(page_content, F("Uptime"), delayToString(millis() - time_point_device_start_ms));
#if defined(ESP8266)
	add_table_row_from_value(page_content, F("Reset Reason"), ESP.getResetReason());
#endif
	if (cfg::sds_read)
	{
		page_content += FPSTR(EMPTY_ROW);
		add_table_row_from_value(page_content, FPSTR(SENSORS_SDS011), last_value_SDS_version);
	}
	if (cfg::npm_read)
	{
		page_content += FPSTR(EMPTY_ROW);
		add_table_row_from_value(page_content, FPSTR(SENSORS_NPM), last_value_NPM_version);
	}
	if (cfg::scd30_read)
	{
		if (scd30.getAutoSelfCalibration() == true)
			add_table_row_from_value(page_content, F("SCD30 Auto Calibration"), "enabled");
		else
			add_table_row_from_value(page_content, F("SCD30 Auto Calibration"), "disabled");
		uint16_t settingVal;
		scd30.getMeasurementInterval(&settingVal);
		add_table_row_from_value(page_content, F("SCD30 measurement interval"), String(settingVal));
		scd30.getTemperatureOffset(&settingVal);
		add_table_row_from_value(page_content, F("SCD30 temperature offset"), String(settingVal));
	}

	page_content += FPSTR(EMPTY_ROW);
	page_content += F("<tr><td colspan='2'><b>" INTL_ERROR "</b></td></tr>");
	String wifiStatus(WiFi_error_count);
	wifiStatus += '/';
	wifiStatus += String(last_signal_strength);
	wifiStatus += '/';
	wifiStatus += String(last_disconnect_reason);
	add_table_row_from_value(page_content, F("WiFi"), wifiStatus);
	if (cfg::bmx280_read && (bmx280_rueckholungen || bmx280_init_failed))
	{
		String bmx(bmx280_init_failed ? F("nicht gefunden") : F("in Betrieb"));
		bmx += F(", ");
		bmx += String(bmx280_rueckholungen);
		bmx += (bmx280_rueckholungen == 1) ? F(" Rückholung") : F(" Rückholungen");
		if (bmx280_letzter_befund.length())
		{
			bmx += F(", zuletzt ");
			bmx += bmx280_letzter_befund;
		}
		add_table_row_from_value(page_content, F("BMx280"), bmx);
	}

	if (last_update_returncode != 0)
	{
		add_table_row_from_value(page_content, F("OTA Return"),
								 last_update_returncode > 0 ? String(last_update_returncode) : HTTPClient::errorToString(last_update_returncode));
	}
	for (unsigned int i = 0; i < LoggerCount; ++i)
	{
		if (loggerConfigs[i].errors)
		{
			const __FlashStringHelper *logger = loggerDescription(i);
			if (logger)
			{
				String fehler(loggerConfigs[i].errors);
				if (ziel_ausgesetzt(i))
				{
					fehler += F(", ausgesetzt ");
					fehler += ziel_pause_text(i);
				}
				add_table_row_from_value(page_content, logger, fehler);
			}
		}
	}

	if (last_sendData_returncode != 0)
	{
		add_table_row_from_value(page_content, F("Data Send Return"),
								 last_sendData_returncode > 0 ? String(last_sendData_returncode) : HTTPClient::errorToString(last_sendData_returncode));
	}
	if (cfg::sds_read)
	{
		add_table_row_from_value(page_content, FPSTR(SENSORS_SDS011), String(SDS_error_count));
	}
	if (cfg::npm_read)
	{
		add_table_row_from_value(page_content, FPSTR(SENSORS_NPM), String(NPM_error_count));
	}
	if (cfg::sps30_read)
	{
		add_table_row_from_value(page_content, FPSTR(SENSORS_SPS30), String(SPS30_read_error_counter));
	}

	server.sendContent(page_content);
	page_content = emptyString;

	if (count_sends > 0)
	{
		page_content += FPSTR(EMPTY_ROW);
		add_table_row_from_value(page_content, F(INTL_NUMBER_OF_MEASUREMENTS), String(count_sends));
		if (sending_time > 0)
		{
			add_table_row_from_value(page_content, F(INTL_TIME_SENDING_MS), String(sending_time), "ms");
		}
	}

	page_content += FPSTR(TABLE_TAG_CLOSE_BR);
	end_html_page(page_content);
}

/*****************************************************************
 * Webserver read serial ring buffer                             *
 *****************************************************************/
static void webserver_serial()
{
	String s(Debug.popLines());

	server.send(s.length() ? 200 : 204, FPSTR(TXT_CONTENT_TYPE_TEXT_PLAIN), s);
}

/*****************************************************************
 * Webserver set debug level                                     *
 *****************************************************************/
static void webserver_debug_level()
{
	if (!webserver_request_auth())
	{
		return;
	}

	RESERVE_STRING(page_content, LARGE_STR);
	start_html_page(page_content, FPSTR(INTL_DEBUG_LEVEL));

	if (server.hasArg("lvl"))
	{
		debug_outln_info(F("ws: debug level ..."));

		const int lvl = server.arg("lvl").toInt();
		if (lvl >= 0 && lvl <= 5)
		{
			cfg::debug = lvl;
			page_content += F("<h3>");
			page_content += FPSTR(INTL_DEBUG_SETTING_TO);
			page_content += ' ';

			const __FlashStringHelper *lvlText;
			switch (lvl)
			{
			case DEBUG_ERROR:
				lvlText = F(INTL_ERROR);
				break;
			case DEBUG_WARNING:
				lvlText = F(INTL_WARNING);
				break;
			case DEBUG_MIN_INFO:
				lvlText = F(INTL_MIN_INFO);
				break;
			case DEBUG_MED_INFO:
				lvlText = F(INTL_MED_INFO);
				break;
			case DEBUG_MAX_INFO:
				lvlText = F(INTL_MAX_INFO);
				break;
			default:
				lvlText = F(INTL_NONE);
			}

			page_content += lvlText;
			page_content += F(".</h3>");
		}
	}

	page_content += F("<br/><pre id='slog' class='panels'>");
	page_content += Debug.popLines();
	page_content += F("</pre>");
	page_content += F("<script>"
					  "function slog_update() {"
					  "fetch('/serial').then(r => r.text()).then((r) => {"
					  "document.getElementById('slog').innerText += r;}).catch(err => console.log(err));};"
					  "setInterval(slog_update, 3000);"
					  "</script>");
	page_content += F("<h4>");
	page_content += FPSTR(INTL_DEBUG_SETTING_TO);
	page_content += F("</h4>"
					  "<table style='width:100%;'>"
					  "<tr><td style='width:25%;'><a class='b' href='/debug?lvl=0'>" INTL_NONE "</a></td>"
					  "<td style='width:25%;'><a class='b' href='/debug?lvl=1'>" INTL_ERROR "</a></td>"
					  "<td style='width:25%;'><a class='b' href='/debug?lvl=3'>" INTL_MIN_INFO "</a></td>"
					  "<td style='width:25%;'><a class='b' href='/debug?lvl=5'>" INTL_MAX_INFO "</a></td>"
					  "</tr><tr>"
					  "</tr>"
					  "</table>");

	end_html_page(page_content);
}

/*****************************************************************
 * Webserver remove config                                       *
 *****************************************************************/
static void webserver_removeConfig()
{
	if (!webserver_request_auth())
	{
		return;
	}

	RESERVE_STRING(page_content, LARGE_STR);
	start_html_page(page_content, FPSTR(INTL_DELETE_CONFIG));
	debug_outln_info(F("ws: removeConfig ..."));

	if (server.method() == HTTP_GET)
	{
		page_content += FPSTR(WEB_REMOVE_CONFIG_CONTENT);
	}
	else
	{
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"
		// Silently remove the desaster backup
		SPIFFS.remove(F("/config.json.old"));
		if (SPIFFS.exists(F("/config.json")))
		{ //file exists
			debug_outln_info(F("removing config.json..."));
			if (SPIFFS.remove(F("/config.json")))
			{
				page_content += F("<h3>" INTL_CONFIG_DELETED ".</h3>");
			}
			else
			{
				page_content += F("<h3>" INTL_CONFIG_CAN_NOT_BE_DELETED ".</h3>");
			}
		}
		else
		{
			page_content += F("<h3>" INTL_CONFIG_NOT_FOUND ".</h3>");
		}
#pragma GCC diagnostic pop
	}
	end_html_page(page_content);
}

/*****************************************************************
 * Webserver reset NodeMCU                                       *
 *****************************************************************/
static void webserver_reset()
{
	if (!webserver_request_auth())
	{
		return;
	}

	// "Neu starten" auf der Konfigurationsseite: kurze, vollstaendige Antwort, damit sie
	// den Browser erreicht, bevor das WLAN abschaltet.
	if (server.method() == HTTP_POST && server.hasArg(F("ajax")))
	{
		debug_outln_info(F("ws: reset ..."));
		server.send(200, FPSTR(TXT_CONTENT_TYPE_TEXT_PLAIN), String(FPSTR(INTL_SENSOR_IS_REBOOTING)));
		server.client().flush();
		sensor_restart();
		return;
	}

	String page_content;
	page_content.reserve(512);

	start_html_page(page_content, FPSTR(INTL_RESTART_SENSOR));
	debug_outln_info(F("ws: reset ..."));

	if (server.method() == HTTP_GET)
	{
		page_content += FPSTR(WEB_RESET_CONTENT);
	}
	else
	{
		// Erst die Seite abschliessen, dann neu starten - sonst bleibt der Browser auf
		// einer halben Seite stehen.
		page_content += FPSTR(INTL_SENSOR_IS_REBOOTING);
		end_html_page(page_content);
		sensor_restart();
		return;
	}
	end_html_page(page_content);
}

/*****************************************************************
 * Webserver data.json                                           *
 *****************************************************************/
static void webserver_data_json()
{
	String s1;
	unsigned long age = 0;

	debug_outln_info(F("ws: data json..."));
	if (!count_sends)
	{
		s1 = FPSTR(data_first_part);
		s1 += "]}";
		age = cfg::sending_intervall_ms - msSince(starttime);
		if (age > cfg::sending_intervall_ms)
		{
			age = 0;
		}
		age = 0 - age;
	}
	else
	{
		s1 = last_data_string;
		age = msSince(starttime);
		if (age > cfg::sending_intervall_ms)
		{
			age = 0;
		}
	}
	String s2 = F(", \"age\":\"");
	s2 += String((long)((age + 500) / 1000));
	s2 += F("\", \"sensordatavalues\"");
	s1.replace(F(", \"sensordatavalues\""), s2);
	server.send(200, FPSTR(TXT_CONTENT_TYPE_JSON), s1);
}

/*****************************************************************
 * Webserver metrics endpoint                                    *
 *****************************************************************/
static void webserver_metrics_endpoint()
{
	debug_outln_info(F("ws: /metrics"));
	RESERVE_STRING(page_content, XLARGE_STR);
	page_content = F("software_version{version=\"" SOFTWARE_VERSION_STR "\",$i} 1\nuptime_ms{$i} $u\nsending_intervall_ms{$i} $s\nnumber_of_measurements{$i} $c\n");
	String id(F("node=\"" SENSOR_BASENAME));
	id += esp_chipid;
	id += '\"';
	page_content.replace("$i", id);
	page_content.replace("$u", String(msSince(time_point_device_start_ms)));
	page_content.replace("$s", String(cfg::sending_intervall_ms));
	page_content.replace("$c", String(count_sends));
	DynamicJsonDocument json2data(JSON_BUFFER_SIZE);
	DeserializationError err = deserializeJson(json2data, last_data_string);
	if (!err)
	{
		for (JsonObject measurement : json2data[FPSTR(JSON_SENSOR_DATA_VALUES)].as<JsonArray>())
		{
			page_content += measurement["value_type"].as<const char *>();
			page_content += '{';
			page_content += id;
			page_content += "} ";
			page_content += measurement["value"].as<const char *>();
			page_content += '\n';
		}
		page_content += F("last_sample_age_ms{");
		page_content += id;
		page_content += "} ";
		page_content += String(msSince(starttime));
		page_content += '\n';
	}
	else
	{
		debug_outln_error(FPSTR(DBG_TXT_DATA_READ_FAILED));
	}
	page_content += F("# EOF\n");
	debug_outln(page_content, DEBUG_MED_INFO);
	server.send(200, FPSTR(TXT_CONTENT_TYPE_TEXT_PLAIN), page_content);
}

/*****************************************************************
 * Webserver Images                                              *
 *****************************************************************/

static void webserver_favicon()
{
	server.sendHeader(F("Cache-Control"), F("max-age=2592000, public"));

	server.send_P(200, TXT_CONTENT_TYPE_IMAGE_PNG,
				  LUFTDATEN_INFO_LOGO_PNG, LUFTDATEN_INFO_LOGO_PNG_SIZE);
}

static void webserver_static()
{
	server.sendHeader(F("Cache-Control"), F("max-age=2592000, public"));

	if (server.arg(String('r')) == F("logo"))
	{
		server.send_P(200, TXT_CONTENT_TYPE_IMAGE_PNG,
					  LUFTDATEN_INFO_LOGO_PNG, LUFTDATEN_INFO_LOGO_PNG_SIZE);
	}
	else if (server.arg(String('r')) == F("css"))
	{
		server.send_P(200, TXT_CONTENT_TYPE_TEXT_CSS,
					  WEB_PAGE_STATIC_CSS, sizeof(WEB_PAGE_STATIC_CSS) - 1);
	}
	else
	{
		webserver_not_found();
	}
}

/*****************************************************************
 * Webserver page not found                                      *
 *****************************************************************/
static void webserver_not_found()
{
	last_page_load = millis();
	debug_outln_info(F("ws: not found ..."));
	if (WiFi.status() != WL_CONNECTED)
	{
		if ((server.uri().indexOf(F("success.html")) != -1) || (server.uri().indexOf(F("detect.html")) != -1))
		{
			server.send(200, FPSTR(TXT_CONTENT_TYPE_TEXT_HTML), FPSTR(WEB_IOS_REDIRECT));
		}
		else
		{
			sendHttpRedirect();
		}
	}
	else
	{
		server.send(404, FPSTR(TXT_CONTENT_TYPE_TEXT_PLAIN), F("Not found."));
	}
}

/*****************************************************************
 * Webserver setup                                               *
 *****************************************************************/
static void setup_webserver()
{
	server.on("/", webserver_root);
	server.on(F("/config"), webserver_config);
	server.on(F("/wifi"), webserver_wifi);
	server.on(F("/values"), webserver_values);
	server.on(F("/status"), webserver_status);
	server.on(F("/generate_204"), webserver_config);
	server.on(F("/fwlink"), webserver_config);
	server.on(F("/debug"), webserver_debug_level);
	server.on(F("/serial"), webserver_serial);
	server.on(F("/removeConfig"), webserver_removeConfig);
	server.on(F("/reset"), webserver_reset);
	server.on(F("/data.json"), webserver_data_json);
	server.on(F("/metrics"), webserver_metrics_endpoint);
	server.on(F("/favicon.ico"), webserver_favicon);
	server.on(F(STATIC_PREFIX), webserver_static);
	server.onNotFound(webserver_not_found);

	debug_outln_info(F("Starting Webserver... "), WiFi.localIP().toString());
	server.begin();
}

static int selectChannelForAp()
{
	std::array<int, 14> channels_rssi;
	std::fill(channels_rssi.begin(), channels_rssi.end(), -100);

	for (unsigned i = 0; i < std::min((uint8_t)14, count_wifiInfo); i++)
	{
		if (wifiInfo[i].RSSI > channels_rssi[wifiInfo[i].channel])
		{
			channels_rssi[wifiInfo[i].channel] = wifiInfo[i].RSSI;
		}
	}

	if ((channels_rssi[1] < channels_rssi[6]) && (channels_rssi[1] < channels_rssi[11]))
	{
		return 1;
	}
	else if ((channels_rssi[6] < channels_rssi[1]) && (channels_rssi[6] < channels_rssi[11]))
	{
		return 6;
	}
	else
	{
		return 11;
	}
}

/*****************************************************************
 * WifiConfig                                                    *
 *****************************************************************/
static void wifiConfig()
{
	debug_outln_info(F("Starting WiFiManager"));
	debug_outln_info(F("AP ID: "), String(cfg::fs_ssid));
	debug_outln_info(F("Password: "), String(cfg::fs_pwd));

	wificonfig_loop = true;

	WiFi.disconnect(true);
	debug_outln_info(F("scan for wifi networks..."));
	int8_t scanReturnCode = WiFi.scanNetworks(false /* scan async */, true /* show hidden networks */);
	if (scanReturnCode < 0)
	{
		debug_outln_error(F("WiFi scan failed. Treating as empty. "));
		count_wifiInfo = 0;
	}
	else
	{
		count_wifiInfo = (uint8_t)scanReturnCode;
	}

	delete[] wifiInfo;
	wifiInfo = new struct_wifiInfo[std::max(count_wifiInfo, (uint8_t)1)];

	for (unsigned i = 0; i < count_wifiInfo; i++)
	{
		String SSID;
		uint8_t *BSSID;

		memset(&wifiInfo[i], 0, sizeof(struct_wifiInfo));
#if defined(ESP8266)
		WiFi.getNetworkInfo(i, SSID, wifiInfo[i].encryptionType,
							wifiInfo[i].RSSI, BSSID, wifiInfo[i].channel,
							wifiInfo[i].isHidden);
#else
		WiFi.getNetworkInfo(i, SSID, wifiInfo[i].encryptionType,
							wifiInfo[i].RSSI, BSSID, wifiInfo[i].channel);
#endif
		SSID.toCharArray(wifiInfo[i].ssid, sizeof(wifiInfo[0].ssid));
	}

	// Use 13 channels if locale is not "EN"
	wifi_country_t wifi;
	wifi.policy = WIFI_COUNTRY_POLICY_MANUAL;
	strcpy(wifi.cc, INTL_LANG);
	wifi.nchan = (INTL_LANG[0] == 'E' && INTL_LANG[1] == 'N') ? 11 : 13;
	wifi.schan = 1;

#if defined(ESP8266)
	wifi_set_country(&wifi);
#endif

	WiFi.mode(WIFI_AP);
	const IPAddress apIP(
		default_ip_first_octet, 
		default_ip_second_octet, 
		default_ip_third_octet, 
		default_ip_fourth_octet);
		
	WiFi.softAPConfig(apIP, apIP, IPAddress(255, 255, 255, 0));
	WiFi.softAP(cfg::fs_ssid, cfg::fs_pwd, selectChannelForAp());
	// In case we create a unique password at first start
	debug_outln_info(F("AP Password is: "), cfg::fs_pwd);

	DNSServer dnsServer;
	// Ensure we don't poison the client DNS cache
	dnsServer.setTTL(0);
	dnsServer.setErrorReplyCode(DNSReplyCode::NoError);
	dnsServer.start(53, "*", apIP); // 53 is port for DNS server

	setup_webserver();

	// 10 minutes timeout for wifi config
	last_page_load = millis();
	while ((millis() - last_page_load) < cfg::time_for_wifi_config + 500)
	{
		dnsServer.processNextRequest();
		server.handleClient();
#if defined(ESP8266)
		wdt_reset(); // nodemcu is alive
		MDNS.update();
#endif
		yield();
	}

	WiFi.softAPdisconnect(true);

	wifi.policy = WIFI_COUNTRY_POLICY_MANUAL;
	strcpy(wifi.cc, INTL_LANG);
	wifi.nchan = 13;
	wifi.schan = 1;

#if defined(ESP8266)
	wifi_set_country(&wifi);
#endif

	WiFi.mode(WIFI_STA);

	dnsServer.stop();
	delay(100);

	debug_outln_info(FPSTR(DBG_TXT_CONNECTING_TO), cfg::wlanssid);

	if( *cfg::wlanpwd ) // non-empty password
	{
		WiFi.begin(cfg::wlanssid, cfg::wlanpwd);
	}
	else  // empty password: WiFi AP without a password, e.g. "freifunk" or the like
	{
		WiFi.begin(cfg::wlanssid); // since somewhen, the espressif API changed semantics: no password need the 1 args call since.
	}

	debug_outln_info(F("---- Result Webconfig ----"));
	debug_outln_info(F("WLANSSID: "), cfg::wlanssid);
	debug_outln_info(FPSTR(DBG_TXT_SEP));
	debug_outln_info_bool(F("PPD: "), cfg::ppd_read);
	debug_outln_info_bool(F("SDS: "), cfg::sds_read);
	debug_outln_info_bool(F("PMS: "), cfg::pms_read);
	debug_outln_info_bool(F("HPM: "), cfg::hpm_read);
	debug_outln_info_bool(F("SPS30: "), cfg::sps30_read);
	debug_outln_info_bool(F("NPM: "), cfg::npm_read);
	debug_outln_info_bool(F("DHT: "), cfg::dht_read);
	debug_outln_info_bool(F("SOIL: "), cfg::soil_read);
	if (cfg::dht_read)
	{
		debug_outln_info(F("Hinweis: DHT22 aktiv auf D7, Pumpe Bereich 2 deaktiviert."));
	}
	else
	{
		debug_outln_info(F("Hinweis: DHT22 aus, Pumpe Bereich 2 kann D7 verwenden."));
	}
	debug_outln_info_bool(F("DS18B20: "), cfg::ds18b20_read);
	debug_outln_info_bool(F("HTU21D: "), cfg::htu21d_read);
	debug_outln_info_bool(F("BMP: "), cfg::bmp_read);
	debug_outln_info_bool(F("DNMS: "), cfg::dnms_read);
	debug_outln_info(FPSTR(DBG_TXT_SEP));
	debug_outln_info_bool(F("SensorCommunity: "), cfg::send2dusti);
	debug_outln_info_bool(F("Madavi: "), cfg::send2madavi);
	debug_outln_info_bool(F("CSV: "), cfg::send2csv);
	debug_outln_info(FPSTR(DBG_TXT_SEP));
	debug_outln_info_bool(F("Autoupdate: "), cfg::auto_update);
	debug_outln_info_bool(F("Display: "), cfg::has_display);
	debug_outln_info_bool(F("LCD 1602: "), !!lcd_1602);
	debug_outln_info(F("Debug: "), String(cfg::debug));
	wificonfig_loop = false;
}

static void waitForWifiToConnect(int maxRetries)
{
	int retryCount = 0;
	while ((WiFi.status() != WL_CONNECTED) && (retryCount < maxRetries))
	{
		delay(500);
		debug_out(".", DEBUG_MIN_INFO);
		++retryCount;
	}
}

/*****************************************************************
 * WiFi auto connecting script                                   *
 *****************************************************************/

static WiFiEventHandler disconnectEventHandler;

static void connectWifi()
{
	display_debug(F("Connecting to"), String(cfg::wlanssid));
#if defined(ESP8266)
	// Enforce Rx/Tx calibration
	system_phy_set_powerup_option(1);
	// 20dBM == 100mW == max tx power allowed in europe
	WiFi.setOutputPower(20.0f);
	if (cfg::powersave) {
		WiFi.setSleepMode(WIFI_MODEM_SLEEP);
	} else {
		WiFi.setSleepMode(WIFI_NONE_SLEEP);
	}
	WiFi.setPhyMode(WIFI_PHY_MODE_11N);
	delay(100);

	disconnectEventHandler = WiFi.onStationModeDisconnected([](const WiFiEventStationModeDisconnected &evt)
															{ last_disconnect_reason = evt.reason; });
#endif
	if (WiFi.getAutoConnect())
	{
		WiFi.setAutoConnect(false);
	}
	if (!WiFi.getAutoReconnect())
	{
		WiFi.setAutoReconnect(true);
	}

	// Use 13 channels for connect to known AP
	wifi_country_t wifi;
	wifi.policy = WIFI_COUNTRY_POLICY_MANUAL;
	strcpy(wifi.cc, INTL_LANG);
	wifi.nchan = 13;
	wifi.schan = 1;

#if defined(ESP8266)
	wifi_set_country(&wifi);
#endif

	WiFi.mode(WIFI_STA);

#if defined(ESP8266)
	WiFi.hostname(cfg::fs_ssid);
	if (addr_static_ip.fromString(cfg::static_ip) && addr_static_subnet.fromString(cfg::static_subnet) && addr_static_gateway.fromString(cfg::static_gateway) && addr_static_dns.fromString(cfg::static_dns))
	{
		//ESP argument order is: ip, gateway, subnet, dns1
		//Arduino arg order is:  ip, dns, gateway, subnet.
		//To allow compatibility, check first octet of 3rd arg. If 255, interpret as ESP order, otherwise Arduino order.
		//Here ESP order is used
		WiFi.config(addr_static_ip, addr_static_gateway, addr_static_subnet, addr_static_dns, addr_static_dns);
	}
#endif

#if defined(ESP32)
	WiFi.setHostname(cfg::fs_ssid);
#endif

	WiFi.begin(cfg::wlanssid, cfg::wlanpwd); // Start WiFI

	debug_outln_info(FPSTR(DBG_TXT_CONNECTING_TO), cfg::wlanssid);

	waitForWifiToConnect(40);
	debug_outln_info(emptyString);
	if (WiFi.status() != WL_CONNECTED)
	{
		String fss(cfg::fs_ssid);
		display_debug(fss.substring(0, 16), fss.substring(16));

		wifi.policy = WIFI_COUNTRY_POLICY_AUTO;

#if defined(ESP8266)
		wifi_set_country(&wifi);
#endif

		wifiConfig();
		if (WiFi.status() != WL_CONNECTED)
		{
			waitForWifiToConnect(20);
			debug_outln_info(emptyString);
		}
	}
	debug_outln_info(F("WiFi connected, IP is: "), WiFi.localIP().toString());
	last_signal_strength = WiFi.RSSI();

	if (MDNS.begin(cfg::fs_ssid))
	{
		MDNS.addService("http", "tcp", 80);
		MDNS.addServiceTxt("http", "tcp", "PATH", "/config");
	}
}

static WiFiClient *getNewLoggerWiFiClient(const LoggerEntry logger)
{

	WiFiClient *_client;
	if (loggerConfigs[logger].session)
	{
		_client = new WiFiClientSecure;
#if defined(ESP8266)
		static_cast<WiFiClientSecure *>(_client)->setSession(loggerConfigs[logger].session);
		static_cast<WiFiClientSecure *>(_client)->setBufferSizes(1024, TCP_MSS > 1024 ? 2048 : 1024);
		//static_cast<WiFiClientSecure *>(_client)->setSSLVersion(BR_TLS12, BR_TLS12);
		switch (logger)
		{
		case Loggeraircms:
		case LoggerInflux:
		case LoggerCustom:
		case LoggerFSapp:
			static_cast<WiFiClientSecure *>(_client)->setInsecure();
			break;
		default:
			configureCACertTrustAnchor(static_cast<WiFiClientSecure *>(_client));
		}
#endif
	}
	else
	{
		_client = new WiFiClient;
	}
	return _client;
}

/*****************************************************************
 * Aussetzen bei Serverausfall                                   *
 *****************************************************************/
// Antwortet ein Ziel gar nicht, wartet sendData() bei jedem Versuch die volle
// Zeitgrenze SENDE_ZEITGRENZE_MS ab, und so lange steht die Schleife still.
// Ein Ziel, das zweimal in Folge nicht antwortet, wird deshalb ausgesetzt: zuerst
// fuer 5 Minuten, nach jedem weiteren vergeblichen Versuch doppelt so lange,
// hoechstens 60 Minuten. Die eigene InfluxDB pausiert hoechstens 5 Minuten, damit
// Grafana nach einer Stoerung schnell wieder Daten bekommt. Antwortet der Server,
// auch mit einer Fehlermeldung wie HTTP 500, endet die Pause sofort - eine Antwort
// kostet keine Wartezeit. Fehlschlaege bei getrenntem WLAN zaehlen nicht, das ist
// kein Ausfall des Servers. Waehrend einer Pause gehen die Messwerte fuer dieses
// Ziel verloren; zwischenspeichern kann das Geraet sie nicht.
constexpr uint8_t ZIEL_VERSUCHE_BIS_PAUSE = 2;

// Zeitgrenze je Sendeversuch. Sie gilt fuer Namensaufloesung, Verbindungsaufbau,
// TLS-Aushandlung und Antwort gleichermassen. Frueher waren es 20 s - so lange stand
// das Geraet bei jedem Ziel ohne Antwort still, und es fiel eine Messrunde aus. 5 s
// liegen sicher unter dem Rundenabstand (knapp 9 s bei 60 s und 6 Runden) und weit
// ueber der Dauer einer erfolgreichen Sendung: Alle Ziele zusammen brauchten am
// 07.11.2026 auf beiden Geraeten knapp 3 s.
constexpr uint16_t SENDE_ZEITGRENZE_MS = 5000;
constexpr unsigned long ZIEL_PAUSE_ERSTE_MS = 5UL * 60UL * 1000UL;
constexpr unsigned long ZIEL_PAUSE_HOECHSTENS_MS = 60UL * 60UL * 1000UL;
constexpr unsigned long ZIEL_PAUSE_HOECHSTENS_INFLUX_MS = 5UL * 60UL * 1000UL;

struct ZielPause
{
	uint8_t ohne_antwort;    // Versuche ohne Antwort in Folge, solange keine Pause lief
	unsigned long beginn_ms; // Beginn der laufenden oder letzten Pause
	unsigned long dauer_ms;  // Laenge der laufenden oder letzten Pause, 0 = keine
	unsigned long zyklus;    // count_sends + 1 beim letzten Versuch ohne Antwort, 0 = keiner
};
static ZielPause ziel_pause[LoggerCount];

static bool ziel_ausgesetzt(const unsigned i)
{
	return ziel_pause[i].dauer_ms && (millis() - ziel_pause[i].beginn_ms) < ziel_pause[i].dauer_ms;
}

// "bis 15:42 Uhr", solange die Uhr nicht gestellt ist "für 37 min"
static String ziel_pause_text(const unsigned i)
{
	const unsigned long vergangen = millis() - ziel_pause[i].beginn_ms;
	const unsigned long rest_s = vergangen < ziel_pause[i].dauer_ms ? (ziel_pause[i].dauer_ms - vergangen + 999UL) / 1000UL : 0UL;
	String text;
	if (timeIsSynced())
	{
		text = F("bis ");
		text += timeOfDayStringIn(rest_s);
		text += F(" Uhr");
	}
	else
	{
		text = F("für ");
		text += String((rest_s + 59UL) / 60UL);
		text += F(" min");
	}
	return text;
}

// true, wenn das Ziel jetzt nicht angesprochen wird
static bool ziel_ueberspringen(const LoggerEntry logger)
{
	if (ziel_ausgesetzt(logger))
	{
		debug_log_status(F("Senden"), String(loggerDescription(logger)), String(F("ausgesetzt ")) + ziel_pause_text(logger));
		return true;
	}
	// sensor.community bekommt je Sensor eine eigene Sendung. Blieb in diesem
	// Messzyklus schon eine ohne Antwort, die uebrigen nicht auch noch abwarten.
	if (ziel_pause[logger].zyklus == count_sends + 1)
	{
		debug_log_status(F("Senden"), String(loggerDescription(logger)), F("übersprungen, in diesem Messzyklus schon ohne Antwort"));
		return true;
	}
	return false;
}

// Ergebnis eines Versuchs auswerten; result wie von http.POST(), kleiner 0 = keine Antwort
static void ziel_ergebnis(const LoggerEntry logger, const int result)
{
	ZielPause &p = ziel_pause[logger];
	if (result > 0)
	{
		if (p.dauer_ms)
		{
			debug_log_status(F("Senden"), String(loggerDescription(logger)), F("antwortet wieder, Pause beendet"));
		}
		p.ohne_antwort = 0;
		p.dauer_ms = 0;
		p.zyklus = 0;
		return;
	}
	if (result == 0 || WiFi.status() != WL_CONNECTED)
	{
		return;
	}
	p.zyklus = count_sends + 1;
	// Nach einer Pause genuegt ein vergeblicher Versuch fuer die naechste, laengere Pause.
	if (!p.dauer_ms && ++p.ohne_antwort < ZIEL_VERSUCHE_BIS_PAUSE)
	{
		return;
	}
	const unsigned long hoechstens = (logger == LoggerInflux) ? ZIEL_PAUSE_HOECHSTENS_INFLUX_MS : ZIEL_PAUSE_HOECHSTENS_MS;
	p.dauer_ms = p.dauer_ms ? p.dauer_ms * 2UL : ZIEL_PAUSE_ERSTE_MS;
	if (p.dauer_ms > hoechstens)
	{
		p.dauer_ms = hoechstens;
	}
	p.beginn_ms = millis();
	p.ohne_antwort = 0;
	debug_log_status(F("Senden"), String(loggerDescription(logger)), String(F("keine Antwort, ausgesetzt ")) + ziel_pause_text(logger));
}

/*****************************************************************
 * send data to rest api                                         *
 *****************************************************************/
static unsigned long sendData(const LoggerEntry logger, const String &data, const int pin, const char *host, const char *url)
{

	unsigned long start_send = millis();
	const __FlashStringHelper *contentType;
	int result = 0;

	if (ziel_ueberspringen(logger))
	{
		return millis() - start_send;
	}

	String s_Host(FPSTR(host));
	String s_url(FPSTR(url));

	switch (logger)
	{
	case Loggeraircms:
		contentType = FPSTR(TXT_CONTENT_TYPE_TEXT_PLAIN);
		break;
	case LoggerInflux:
		contentType = FPSTR(TXT_CONTENT_TYPE_INFLUXDB);
		break;
	default:
		contentType = FPSTR(TXT_CONTENT_TYPE_JSON);
		break;
	}

	std::unique_ptr<WiFiClient> client(getNewLoggerWiFiClient(logger));

	HTTPClient http;
	http.setTimeout(SENDE_ZEITGRENZE_MS);
	http.setUserAgent(SOFTWARE_VERSION + '/' + esp_chipid + '/' + esp_mac_id);
	http.setReuse(false);
	bool send_success = false;
	if (logger == LoggerCustom && (*cfg::user_custom || *cfg::pwd_custom))
	{
		http.setAuthorization(cfg::user_custom, cfg::pwd_custom);
	}
	if (logger == LoggerInflux && (*cfg::user_influx || *cfg::pwd_influx))
	{
		http.setAuthorization(cfg::user_influx, cfg::pwd_influx);
	}
	if (http.begin(*client, s_Host, loggerConfigs[logger].destport, s_url, !!loggerConfigs[logger].session))
	{
		http.addHeader(F("Content-Type"), contentType);
		http.addHeader(F("X-Sensor"), String(F(SENSOR_BASENAME)) + esp_chipid);
		http.addHeader(F("X-MAC-ID"), String(F(SENSOR_BASENAME)) + esp_mac_id);
		if (pin)
		{
			http.addHeader(F("X-PIN"), String(pin));
		}
		if (logger == LoggerSensemap && cfg::sensemap_access_token[0] != '\0')
		{
			// Die openSenseMap erwartet den Schluessel ohne "Bearer" oder "Basic".
			http.addHeader(F("Authorization"), cfg::sensemap_access_token);
		}

		result = http.POST(data);

		if (result >= HTTP_CODE_OK && result <= HTTP_CODE_ALREADY_REPORTED)
		{
			debug_log_status(F("Senden"), F("Ergebnis"), String(F("OK (")) + s_Host + String(F(")")));
			send_success = true;
		}
		else
		{
			debug_log_status(F("Senden"), F("Ergebnis"), String(F("Fehler HTTP ")) + String(result));
			if (result >= HTTP_CODE_BAD_REQUEST)
			{
				debug_log_status(F("Senden"), F("Details"), http.getString());
			}
		}
		http.end();
	}
	else
	{
		debug_log_status(F("Senden"), F("Ergebnis"), String(F("Verbindung fehlgeschlagen (")) + s_Host + String(F(")")));
	}

	if (!send_success && result != 0)
	{
		loggerConfigs[logger].errors++;
		last_sendData_returncode = result;
	}
	ziel_ergebnis(logger, result);

	return millis() - start_send;
}

/*****************************************************************
 * Sendewarteschlange                                            *
 *****************************************************************/
// Zum Sendezeitpunkt werden die Datensaetze nur gebildet und hier eingereiht. Hinaus
// gehen sie danach einzeln, hoechstens einer je Durchlauf von loop(). So beginnt die
// neue Periode puenktlich, und zwischen zwei Sendungen laufen Messrunden,
// Pumpensteuerung und Weboberflaeche weiter. Frueher gingen alle Ziele in einem Block
// hinaus, und ein Ziel ohne Antwort hielt das ganze Geraet auf. Jetzt haelt es
// hoechstens einen Durchlauf auf, begrenzt durch SENDE_ZEITGRENZE_MS.
struct SendeAuftrag
{
	LoggerEntry logger;
	int pin;
	String bezeichnung; // fuer das Protokoll
	String host;
	String url;
	String daten;
};
static std::vector<SendeAuftrag> sende_auftraege;
static size_t sende_naechster = 0;		   // Index der naechsten Sendung
static unsigned long sende_dauer_summe = 0; // Dauer der Sendungen dieses Zyklus

// host und url wie bei sendData(), sie werden kopiert - der Aufrufer darf also eine
// temporaere Zeichenkette uebergeben.
static void sende_einreihen(const LoggerEntry logger, const String &bezeichnung, const String &daten,
	const int pin, const char *host, const char *url)
{
	SendeAuftrag a;
	a.logger = logger;
	a.pin = pin;
	a.bezeichnung = bezeichnung;
	a.host = String(FPSTR(host));
	a.url = String(FPSTR(url));
	a.daten = daten;
	sende_auftraege.push_back(std::move(a));
}

static void sende_warteschlange_freigeben()
{
	std::vector<SendeAuftrag>().swap(sende_auftraege);
	sende_naechster = 0;
	sende_dauer_summe = 0;
}

// Zu Beginn eines Sendezeitpunkts. Sendungen, die dann noch anstehen, sind eine
// Periode alt. Sie gehen nicht mehr hinaus, sonst staute sich die Warteschlange auf.
static void sende_reste_verwerfen()
{
	if (sende_naechster < sende_auftraege.size())
	{
		debug_log_status(F("Senden"), F("Warteschlange"),
			String(sende_auftraege.size() - sende_naechster) + F(" Sendung(en) des vorigen Zyklus verworfen"));
	}
	sende_warteschlange_freigeben();
}

// Nach der letzten Sendung eines Zyklus, oder sofort, wenn es nichts zu senden gab.
static void sende_abschliessen()
{
	// https://en.wikipedia.org/wiki/Moving_average#Cumulative_moving_average
	sending_time = (3 * sending_time + sende_dauer_summe) / 4;
	if (sende_dauer_summe > 0)
	{
		debug_outln_info(F("Time for Sending (ms): "), String(sending_time));
	}
	sende_warteschlange_freigeben();
	// Erst nach der letzten Sendung, sonst gingen die Werte dieses Zyklus verloren.
	if (msSince(time_point_device_start_ms) > DURATION_BEFORE_FORCED_RESTART_MS)
	{
		sensor_restart();
	}
}

// Hoechstens eine Sendung je Aufruf, aufgerufen in jedem Durchlauf von loop().
static void sende_naechsten()
{
	if (sende_naechster >= sende_auftraege.size())
	{
		return;
	}
	const SendeAuftrag &a = sende_auftraege[sende_naechster];
	debug_log_status(F("Senden"), a.bezeichnung, F("gestartet"));
	sende_dauer_summe += sendData(a.logger, a.daten, a.pin, a.host.c_str(), a.url.c_str());
	++sende_naechster;
	if (sende_naechster >= sende_auftraege.size())
	{
		sende_abschliessen();
	}
}

/*****************************************************************
 * send single sensor data to sensor.community api                *
 *****************************************************************/
// Bildet den Datensatz eines Sensors und reiht ihn ein, siehe sende_einreihen().
static void sendSensorCommunity(const String &data, const int pin, const __FlashStringHelper *sensorname, const char *replace_str)
{
	if (cfg::send2dusti && data.length())
	{
		RESERVE_STRING(data_sensorcommunity, LARGE_STR);
		data_sensorcommunity = FPSTR(data_first_part);

		data_sensorcommunity += data;
		data_sensorcommunity.remove(data_sensorcommunity.length() - 1);
		data_sensorcommunity.replace(replace_str, emptyString);
		data_sensorcommunity += "]}";
		sende_einreihen(LoggerSensorCommunity, String(F("sensor.community/")) + String(sensorname),
			data_sensorcommunity, pin, HOST_SENSORCOMMUNITY, URL_SENSORCOMMUNITY);
	}
}

/*****************************************************************
 * send data to mqtt api                                         *
 *****************************************************************/
// rejected (see issue #33)

/*****************************************************************
 * send data to influxdb                                         *
 *****************************************************************/
static void create_influxdb_string_from_data(String &data_4_influxdb, const String &data)
{
	DynamicJsonDocument json2data(JSON_BUFFER_SIZE);
	DeserializationError err = deserializeJson(json2data, data);
	if (!err)
	{
		data_4_influxdb += cfg::measurement_name_influx;
		data_4_influxdb += F(",node=" SENSOR_BASENAME);
		data_4_influxdb += esp_chipid + " ";
		for (JsonObject measurement : json2data[FPSTR(JSON_SENSOR_DATA_VALUES)].as<JsonArray>())
		{
			data_4_influxdb += measurement["value_type"].as<const char *>();
			data_4_influxdb += "=";

			if (isNumeric(measurement["value"]))
			{
				//send numerics without quotes
				data_4_influxdb += measurement["value"].as<const char *>();
			}
			else
			{
				//quote string values
				data_4_influxdb += "\"";
				data_4_influxdb += measurement["value"].as<const char *>();
				data_4_influxdb += "\"";
			}
			data_4_influxdb += ",";
		}
		if ((unsigned)(data_4_influxdb.lastIndexOf(',') + 1) == data_4_influxdb.length())
		{
			data_4_influxdb.remove(data_4_influxdb.length() - 1);
		}

		data_4_influxdb += '\n';
	}
	else
	{
		debug_outln_error(FPSTR(DBG_TXT_DATA_READ_FAILED));
	}
}

/*****************************************************************
 * send data as csv to serial out                                *
 *****************************************************************/
static void send_csv(const String &data)
{
	DynamicJsonDocument json2data(JSON_BUFFER_SIZE);
	DeserializationError err = deserializeJson(json2data, data);
	debug_outln_info(F("CSV Output: "), data);
	if (!err)
	{
		String headline = F("Timestamp_ms;");
		String valueline(act_milli);
		valueline += ';';
		for (JsonObject measurement : json2data[FPSTR(JSON_SENSOR_DATA_VALUES)].as<JsonArray>())
		{
			headline += measurement["value_type"].as<const char *>();
			headline += ';';
			valueline += measurement["value"].as<const char *>();
			valueline += ';';
		}
		static bool first_csv_line = true;
		if (first_csv_line)
		{
			if (headline.length() > 0)
			{
				headline.remove(headline.length() - 1);
			}
			Debug.println(headline);
			first_csv_line = false;
		}
		if (valueline.length() > 0)
		{
			valueline.remove(valueline.length() - 1);
		}
		Debug.println(valueline);
	}
	else
	{
		debug_outln_error(FPSTR(DBG_TXT_DATA_READ_FAILED));
	}
}

/*****************************************************************
 * read DHT22 sensor values                                      *
 *****************************************************************/
static void fetchSensorDHT()
{
	debug_outln_verbose(FPSTR(DBG_TXT_START_READING), FPSTR(SENSORS_DHT22));

	int count = 0;
	const int MAX_ATTEMPTS = 5;
	bool gelungen = false;
	while ((count++ < MAX_ATTEMPTS))
	{
		auto t = dht.readTemperature();
		auto h = dht.readHumidity();
		if (isnan(t) || isnan(h))
		{
			delay(100);
			t = dht.readTemperature(false);
			h = dht.readHumidity();
		}
		if (isnan(t) || isnan(h))
		{
			debug_outln_error(F("DHT11/DHT22 read failed"));
		}
		else
		{
			single_DHT_T = t + readCorrectionOffset(cfg::temp_correction);
			single_DHT_H = h;
			avg_sum_DHT_T += single_DHT_T;
			avg_sum_DHT_H += h;
			++avg_n_DHT;
			last_value_DHT_T = avg_sum_DHT_T / avg_n_DHT;
			last_value_DHT_H = avg_sum_DHT_H / avg_n_DHT;
			const String stand = String(F(" (")) + String(avg_n_DHT) + F("/") +
				String(averaging_count()) + F(")");
			debug_log_value(String(FPSTR(SENSORS_DHT22)), String(F("Temperatur")) + stand,
				String(single_DHT_T, 2) + F(" (Mittel ") + String(last_value_DHT_T, 2) + F(")"), F("°C"));
			debug_log_value(String(FPSTR(SENSORS_DHT22)), String(F("Feuchte")) + stand,
				String(single_DHT_H, 2) + F(" (Mittel ") + String(last_value_DHT_H, 2) + F(")"), F("%"));
			gelungen = true;
			break;
		}
	}
	// Fehlwerte nur ohne jede gelungene Messung dieser Periode - sonst loeschte ein
	// einzelner Aussetzer den bereits gebildeten Mittelwert.
	if (!gelungen && avg_n_DHT == 0)
	{
		last_value_DHT_T = -128;
		last_value_DHT_H = -1;
	}

	debug_outln_verbose(FPSTR(DBG_TXT_END_READING), FPSTR(SENSORS_DHT22));
	debug_outln_info(FPSTR(DBG_TXT_SEP));
}

// Gemittelte Werte in den Datensatz schreiben.
static void appendDHTValues(String &s)
{
	if (avg_n_DHT == 0)
	{
		return;
	}
	add_Value2Json(s, F("temperature"), String(last_value_DHT_T));
	add_Value2Json(s, F("humidity"), String(last_value_DHT_H));
	debug_log_status(F("Senden"), String(FPSTR(SENSORS_DHT22)),
		String(F("Mittel aus ")) + String(avg_n_DHT) + F(" Messungen"));
}



/*****************************************************************
 * read soil humidity sensor values
 * watering pump
 *****************************************************************/
static __noinline void fetchSensorSoil()
{
	const uint8_t zone_1_sensor_count = min(cfg::soil_zone_1_sensor_count, unsigned(MAX_SOIL_SENSOR_COUNT));
	const uint8_t zone_2_sensor_count = min(cfg::soil_zone_2_sensor_count, unsigned(MAX_SOIL_SENSOR_COUNT - zone_1_sensor_count));
	const uint8_t soil_sensor_count = zone_1_sensor_count + zone_2_sensor_count;

	// Kopfzeile nur zu Beginn eines Zyklus, mit vollem Datum. Sie waere alle
	// SAMPLETIME_SOIL_MS wiederholt nur Fuellmaterial; einmal je Zyklus markiert sie
	// dagegen beim Durchscrollen den Anfang eines Mittelungsfensters. Die einzelnen
	// Wertzeilen tragen weiterhin die Uhrzeit und nennen ihren Stand im Zyklus.
	// Alle Sensoren laufen im selben Takt, deshalb genuegt der Stand des ersten.
	if (soil_sensor_count > 0 &&
		(soil_cycle_pos[0] == 0 || soil_cycle_pos[0] >= averaging_count()))
	{
		String zyklus(F("===== Mess-Zyklus: "));
		zyklus += timeStampString();
		zyklus += F(" =====");
		// Durchgehende Trennzeile in der Breite der Kopfzeile. Sie wird zur Laufzeit
		// gebildet, weil die Kopfzeile unterschiedlich lang ausfaellt - etwa solange
		// die Uhr noch nicht gestellt ist.
		String linie;
		linie.reserve(zyklus.length());
		while (linie.length() < zyklus.length())
		{
			linie += '=';
		}
		debug_outln_info(linie);
		debug_outln_info(zyklus);
	}
	// Erst nach der Kopfzeile: Sie gehoert zwischen die Sensorbloecke, nicht hinein.
    debug_outln_verbose(FPSTR(DBG_TXT_START_READING), "Soil");

	if (soil_sensor_count > 1)
	{
		pinMode(SOIL_MUX_S0_PIN, OUTPUT);
		pinMode(SOIL_MUX_S1_PIN, OUTPUT);
		pinMode(SOIL_MUX_S2_PIN, OUTPUT);
	}

	float driest_soil_percentage[2] = {100.0, 100.0};
	uint8_t valid_sensor_count[2] = {0, 0};
	for (uint8_t sensor_index = 0; sensor_index < soil_sensor_count; ++sensor_index)
	{
		if (soil_sensor_count > 1)
		{
			digitalWrite(SOIL_MUX_S0_PIN, sensor_index & 0x01);
			digitalWrite(SOIL_MUX_S1_PIN, sensor_index & 0x02);
			digitalWrite(SOIL_MUX_S2_PIN, sensor_index & 0x04);
			delay(5);
		}
		int raw_sum = 0;
		for (uint8_t sample_index = 0; sample_index < SOIL_ADC_SAMPLE_COUNT; ++sample_index)
		{
			raw_sum += analogRead(SOIL_PIN);
			if (sample_index + 1 < SOIL_ADC_SAMPLE_COUNT)
			{
				delay(2);
			}
		}
		// Average several samples: the ESP8266 ADC is noisy (esp. during WiFi TX bursts),
		// and with a narrow low/high band a single noisy sample can flip the pump state.
		const int raw_value = raw_sum / SOIL_ADC_SAMPLE_COUNT;
		last_value_SOIL_RAW[sensor_index] = raw_value;
		const bool out_of_range =
			raw_value < int(cfg::soil_wet_raw_value) || raw_value > int(cfg::soil_dry_raw_value);
		soil_raw_value_out_of_range[sensor_index] = out_of_range;
		const float soil_percentage = constrain(
			map_float(raw_value, cfg::soil_dry_raw_value, cfg::soil_wet_raw_value, 0.0f, 100.0f), 0.0f, 100.0f);
		last_value_SOIL_S[sensor_index] = soil_percentage;
		const uint8_t zone_index = sensor_index < zone_1_sensor_count ? 0 : 1;
		const String soil_sensor_name = String(F("HW-390 ")) + String(sensor_index + 1);
		// Vor der Fallunterscheidung, denn der Zyklus zaehlt jede Messung mit - ob ihr
		// Wert brauchbar war, entscheidet nur ueber die Aufnahme in die Statistik.
		soil_cycle_advance(sensor_index, !out_of_range, soil_percentage);
		// Derselbe Stand, den die Werteseite als n zeigt - so laesst sich eine
		// Protokollzeile einer dort beobachteten Anzeige zuordnen.
		const String soil_param = String(F("Bodenfeuchte (")) +
			String(soil_cycle_pos[sensor_index]) + F("/") + String(averaging_count()) + F(")");
		if (out_of_range)
		{
			// Reading is outside the calibrated wet/dry range (e.g. loose contact or
			// disconnected sensor) - excluded from the watering decision so a faulty
			// sensor cannot force continuous or blocked irrigation of the whole zone.
			// Mit Rohwert und Grenzen protokollieren, sonst laesst sich im Log nicht
			// erkennen, ob der Bereich zu eng gesetzt oder der Sensor defekt ist.
			debug_log_value(soil_sensor_name, soil_param,
				String(F("außerhalb Kalibrierung [roh ")) + String(raw_value) +
				F(" - gültig: ") + String(cfg::soil_wet_raw_value) + F("..") +
				String(cfg::soil_dry_raw_value) + F("] - ignoriert"), nullptr);
		}
		else
		{
			++valid_sensor_count[zone_index];
			if (soil_percentage < driest_soil_percentage[zone_index])
			{
				driest_soil_percentage[zone_index] = soil_percentage;
			}
			// Einzelwert und Mittel nebeneinander, wie auf der Werteseite und wie bei
			// BME280 und DHT22. Die Streuung erst ab zwei Werten - aus einer einzelnen
			// Messung waere sie per Konstruktion 0,0.
			float mittel, streuung;
			soil_history_stats(sensor_index, mittel, streuung);
			String soil_text(soil_percentage, 1);
			soil_text += F(" (Mittel ");
			soil_text += String(mittel, 1);
			if (soil_history_count[sensor_index] >= 2)
			{
				soil_text += F(" ± ");
				soil_text += String(streuung, 1);
			}
			soil_text += F(") % [roh ");
			soil_text += String(raw_value);
			soil_text += F("]");
			debug_log_value(soil_sensor_name, soil_param, soil_text, nullptr);
		}
	}

	auto control_pump = [&](const uint8_t pump_index, const uint8_t pump_pin, const unsigned pump_manual,
		const uint8_t sensor_count, const float driest_percentage, const unsigned low_percentage,
		const unsigned high_percentage) {
		if (pump_manual == 0)
		{
			stop_pump(pump_index, pump_pin);
			pump_reason[pump_index] = PumpAutoReason::ManualOff;
		}
		else if (pump_manual == 1)
		{
			// [ZISTERNE-KRITISCH] Nach Ablauf der Hoechstdauer bleibt die Pumpe aus,
			// auch wenn der Schalter weiterhin auf "an" steht.
			if (pump_manual_timed_out[pump_index])
			{
				stop_pump(pump_index, pump_pin);
				pump_reason[pump_index] = PumpAutoReason::ManualTimeout;
			}
			else
			{
				digitalWrite(pump_pin, LOW);
				PUMP_STATE[pump_index] = true;
				pump_active_since_last_report[pump_index] = true;
				pump_auto_active[pump_index] = false;
				pump_reason[pump_index] = PumpAutoReason::ManualOn;
			}
		}
		else if (sensor_count == 0)
		{
			stop_pump(pump_index, pump_pin);
			pump_reason[pump_index] = PumpAutoReason::NoSensor;
		}
		// [ZISTERNE-KRITISCH] Beide Sperren schalten aktiv ab. Wuerde man sie nur in
		// der Einschaltbedingung pruefen, liefe eine bereits laufende Pumpe weiter,
		// weil die nachfolgenden Zweige den Zustand unveraendert lassen.
		else if (pump_dry_lock[pump_index])
		{
			stop_pump(pump_index, pump_pin);
			pump_reason[pump_index] = PumpAutoReason::DryRunLock;
		}
		else if (pump_daily_budget_exhausted(pump_index))
		{
			stop_pump(pump_index, pump_pin);
			pump_reason[pump_index] = PumpAutoReason::DailyLimit;
		}
		else if (driest_percentage < low_percentage && pump_auto_runtime[pump_index] < pump_auto_max_runtime_ms() &&
			!pump_in_soak(pump_index))
		{
			digitalWrite(pump_pin, LOW);
			PUMP_STATE[pump_index] = true;
			pump_active_since_last_report[pump_index] = true;
			if (!pump_auto_active[pump_index])
			{
				pump_auto_started[pump_index] = millis();
				pump_auto_active[pump_index] = true;
				// [ZISTERNE-KRITISCH] Ausgangswert fuer die Wirksamkeitspruefung.
				// Nur beim allerersten Einschalten einer Serie setzen, damit die
				// Pruefung den gesamten Lauf abdeckt und nicht nur den letzten Burst.
				if (!pump_effect_pending[pump_index])
				{
					pump_effect_start[pump_index] = driest_percentage;
				}
			}
			pump_reason[pump_index] = PumpAutoReason::Running;
		}
		else if (driest_percentage > high_percentage || pump_auto_runtime[pump_index] >= pump_auto_max_runtime_ms())
		{
			stop_pump(pump_index, pump_pin);
			pump_reason[pump_index] = (pump_auto_runtime[pump_index] >= pump_auto_max_runtime_ms())
				? PumpAutoReason::HourlyLimit : PumpAutoReason::AboveHigh;
		}
		else if (pump_manual == 2 && sensor_count > 0)
		{
			// Between thresholds or waiting out the soak pause - state intentionally unchanged.
			pump_reason[pump_index] = pump_in_soak(pump_index) ? PumpAutoReason::Soak : PumpAutoReason::BetweenThresholds;
		}
		// Reason string below already covers the "soil too dry but still soaking" case
		// (PumpAutoReason::Soak includes the remaining pause), so no separate line for it.
		debug_log_value(String(F("Pumpe Bereich ")) + String(pump_index + 1), F("Status"),
			pump_reason_text(pump_index), nullptr);
	};

	// [ZISTERNE-KRITISCH] Wirksamkeitspruefung: Bodenfeuchte vor und nach dem
	// Bewaesserungslauf vergleichen. Nachgemessen wird erst nach der Einsickerzeit,
	// sonst waere der Sensor vom Wasser noch gar nicht erreicht.
	for (uint8_t zone = 0; zone < 2; ++zone)
	{
		if (!pump_effect_pending[zone] || valid_sensor_count[zone] == 0)
		{
			continue;
		}
		if ((long)(millis() - pump_effect_due[zone]) < 0)
		{
			continue; // Einsickerzeit laeuft noch
		}
		pump_effect_pending[zone] = false;
		const unsigned long gelaufen = pump_effect_burst_ms[zone];
		pump_effect_burst_ms[zone] = 0;
		if (pump_effect_start[zone] < 0.0f)
		{
			continue; // kein gueltiger Ausgangswert vorhanden
		}
		const float vorher = pump_effect_start[zone];
		const float nachher = driest_soil_percentage[zone];
		const float anstieg = nachher - vorher;
		pump_effect_delta[zone] = anstieg;
		pump_effect_start[zone] = -1.0f;
		const String bericht = String(F("Pumpe Bereich ")) + String(zone + 1) + F(": ") +
			String(gelaufen / 1000) + F(" s gepumpt, Feuchte ") + String(vorher, 1) +
			F(" % auf ") + String(nachher, 1) + F(" % (Differenz ") + String(anstieg, 1) + F(" %)");

		if (anstieg >= (float)cfg::pump_effect_min_percent)
		{
			pump_effect[zone] = PumpEffect::Wirksam;
			pump_dry_runtime[zone] = 0;
			pump_dry_lock[zone] = false;
			debug_outln_info(bericht + F(" - Bewässerung wirksam."));
		}
		else if (anstieg >= PUMP_EFFECT_NOISE_PERCENT)
		{
			// Es kommt Wasser an, nur zu wenig. Die Pumpe foerdert und ist dabei
			// gekuehlt, also nicht gefaehrdet - daher nur warnen und das
			// Trockenlaufkonto ausdruecklich nicht erhoehen.
			pump_effect[zone] = PumpEffect::ZuGering;
			debug_outln(bericht + F(" - WARNUNG: Anstieg zu gering, gefordert sind ") +
				String(cfg::pump_effect_min_percent) +
				F(" %. Tropfer verstopft, Laufzeit zu kurz oder Sensor zu tief?"), DEBUG_ERROR);
		}
		else
		{
			// Kein messbarer Anstieg: Es kommt nichts an, die Pumpe laeuft trocken.
			pump_effect[zone] = PumpEffect::KeinAnstieg;
			debug_outln(bericht + F(" - WARNUNG: kein Feuchteanstieg. Zisterne leer,") +
				F(" Leitung unterbrochen oder Pumpe defekt?"), DEBUG_ERROR);
			if (cfg::pump_dry_run_minutes > 0)
			{
				pump_dry_runtime[zone] += gelaufen;
				if (!pump_dry_lock[zone] && pump_dry_runtime[zone] >= pump_dry_run_limit_ms())
				{
					pump_dry_lock[zone] = true;
					debug_outln(String(F("Pumpe Bereich ")) + String(zone + 1) + F(": insgesamt ") +
						String(pump_dry_runtime[zone] / 1000) +
						F(" s ohne Feuchteanstieg gepumpt - Zone gesperrt."), DEBUG_ERROR);
				}
			}
		}
	}

	control_pump(0, PUMP_1_PIN, cfg::pump_manual, valid_sensor_count[0], driest_soil_percentage[0],
		cfg::soil_low_percentage, cfg::soil_high_percentage);
	if (second_pump_available())
	{
		control_pump(1, PUMP_2_PIN, cfg::pump_2_manual, valid_sensor_count[1], driest_soil_percentage[1],
			cfg::soil_zone_2_low_percentage, cfg::soil_zone_2_high_percentage);
	}
	else
	{
		PUMP_STATE[1] = false;
	}

    debug_outln_verbose(FPSTR(DBG_TXT_END_READING), "Soil");
	debug_outln_info(FPSTR(DBG_TXT_SEP));
}

// Werte der abgeschlossenen Sendeperiode in den Datensatz schreiben. Bewusst
// getrennt vom Messen: Frueher baute fetchSensorSoil() das JSON selbst, weshalb
// zum Sendezeitpunkt eine zusaetzliche Messung erzwungen werden musste. Die begann
// einen neuen Zyklus, und hinaus ging ein Mittel aus einer einzigen Messung.
static void appendSoilValues(String &s)
{
	const uint8_t zone_1_sensor_count = min(cfg::soil_zone_1_sensor_count, unsigned(MAX_SOIL_SENSOR_COUNT));
	const uint8_t zone_2_sensor_count = min(cfg::soil_zone_2_sensor_count, unsigned(MAX_SOIL_SENSOR_COUNT - zone_1_sensor_count));
	const uint8_t soil_sensor_count = zone_1_sensor_count + zone_2_sensor_count;
	(void)zone_2_sensor_count;

		// Skip publishing readings for sensors currently out of their calibrated range (e.g.
		// unplugged) - sending the clamped value would look like a real, misleading measurement.
		// Send the time-averaged reading (over averaging_count() samples), not the raw single
		// instantaneous value - matches what the /values page shows and is far less noisy.
		float driest_mean[2] = {100.0, 100.0};
		bool zone_has_valid[2] = {false, false};
		for (uint8_t sensor_index = 0; sensor_index < soil_sensor_count; ++sensor_index)
		{
			if (soil_raw_value_out_of_range[sensor_index])
			{
				continue;
			}
			const uint8_t zone_index = sensor_index < zone_1_sensor_count ? 0 : 1;
			float mean, stddev;
			soil_history_stats(sensor_index, mean, stddev);
			if (mean < driest_mean[zone_index])
			{
				driest_mean[zone_index] = mean;
			}
			zone_has_valid[zone_index] = true;
		}
		if (zone_has_valid[0])
		{
			// No separate debug line here - the per-sensor loop below already logs the averaged
			// value(s) actually sent; with one sensor per zone they'd be identical duplicates.
			add_Value2Json(s, F("soil_humidity"), String(driest_mean[0]));
		}
		for (uint8_t sensor_index = 0; sensor_index < soil_sensor_count; ++sensor_index)
		{
			if (soil_raw_value_out_of_range[sensor_index])
			{
				continue;
			}
			float mean, stddev;
			soil_history_stats(sensor_index, mean, stddev);
			const String sensor_name = String(F("soil_humidity_")) + String(sensor_index + 1);
			add_Value2Json(s, sensor_name, String(mean));
			// Hier zaehlt die Datenbasis, nicht der Zyklusstand: Gesendet wird ein Mittel,
			// und dessen Aussagekraft haengt an der Zahl der eingegangenen Messungen.
			// Auf der Werteseite steht daneben n als Stand des Messzyklus - die beiden
			// Zahlen stimmen ueberein, solange keine Messung verworfen wurde.
			debug_log_status(F("Senden"), sensor_name,
				String(mean) + F(" % (Mittel aus ") + String(soil_history_count[sensor_index]) +
				F(" von ") + String(soil_cycle_pos[sensor_index]) + F(" Messungen)"));
		}
		add_Value2Json(s, F("pump_state"), String(pump_active_since_last_report[0] || PUMP_STATE[0] ? 1 : 0));
		add_Value2Json(s, F("pump_state_2"), String(pump_active_since_last_report[1] || PUMP_STATE[1] ? 1 : 0));
		// [ZISTERNE-KRITISCH] Wirksamkeit mitsenden, sonst ist eine erfolglose
		// Bewaesserung aus der Ferne nicht erkennbar: pump_state zeigt nur, dass
		// die Pumpe lief, nicht ob Wasser ankam.
		// 0 = unbekannt, 1 = wirksam, 2 = Anstieg zu gering, 3 = kein Anstieg
		add_Value2Json(s, F("pump_effect"), String((unsigned)pump_effect[0]));
		add_Value2Json(s, F("pump_effect_2"), String((unsigned)pump_effect[1]));

}


/*****************************************************************
 * read HTU21D sensor values                                     *
 *****************************************************************/
static void fetchSensorHTU21D(String &s)
{
	debug_outln_verbose(FPSTR(DBG_TXT_START_READING), FPSTR(SENSORS_HTU21D));

	const auto t = htu21d.readTemperature();
	const auto h = htu21d.readHumidity();
	if (isnan(t) || isnan(h))
	{
		last_value_HTU21D_T = -128.0;
		last_value_HTU21D_H = -1.0;
		debug_outln_error(F("HTU21D read failed"));
	}
	else
	{
		last_value_HTU21D_T = t;
		last_value_HTU21D_H = h;
		add_Value2Json(s, F("HTU21D_temperature"), FPSTR(DBG_TXT_TEMPERATURE), last_value_HTU21D_T);
		add_Value2Json(s, F("HTU21D_humidity"), FPSTR(DBG_TXT_HUMIDITY), last_value_HTU21D_H);
	}

	debug_outln_verbose(FPSTR(DBG_TXT_END_READING), FPSTR(SENSORS_HTU21D));
	debug_outln_info(FPSTR(DBG_TXT_SEP));
}

/*****************************************************************
 * read BMP180 sensor values                                     *
 *****************************************************************/
static void fetchSensorBMP(String &s)
{
	debug_outln_verbose(FPSTR(DBG_TXT_START_READING), FPSTR(SENSORS_BMP180));

	const auto p = bmp.readPressure();
	const auto t = bmp.readTemperature();
	if (isnan(p) || isnan(t))
	{
		last_value_BMP_T = -128.0;
		last_value_BMP_P = -1.0;
		debug_outln_error(F("BMP180 read failed"));
	}
	else
	{
		last_value_BMP_T = t;
		last_value_BMP_P = p;
		add_Value2Json(s, F("BMP_pressure"), FPSTR(DBG_TXT_PRESSURE), last_value_BMP_P);
		add_Value2Json(s, F("BMP_temperature"), FPSTR(DBG_TXT_TEMPERATURE), last_value_BMP_T);
	}
	debug_outln_verbose(FPSTR(DBG_TXT_END_READING), FPSTR(SENSORS_BMP180));
	debug_outln_info(FPSTR(DBG_TXT_SEP));
}

/*****************************************************************
 * read SHT3x sensor values                                      *
 *****************************************************************/
static void fetchSensorSHT3x(String &s)
{
	debug_outln_verbose(FPSTR(DBG_TXT_START_READING), FPSTR(SENSORS_SHT3X));

	const auto t = sht3x.readTemperature();
	const auto h = sht3x.readHumidity();
	if (isnan(h) || isnan(t))
	{
		last_value_SHT3X_T = -128.0;
		last_value_SHT3X_H = -1.0;
		debug_outln_error(F("SHT3X read failed"));
	}
	else
	{
		last_value_SHT3X_T = t;
		last_value_SHT3X_H = h;
		add_Value2Json(s, F("SHT3X_temperature"), FPSTR(DBG_TXT_TEMPERATURE), last_value_SHT3X_T);
		add_Value2Json(s, F("SHT3X_humidity"), FPSTR(DBG_TXT_HUMIDITY), last_value_SHT3X_H);
	}
	debug_outln_verbose(FPSTR(DBG_TXT_END_READING), FPSTR(SENSORS_SHT3X));
	debug_outln_info(FPSTR(DBG_TXT_SEP));
}

/*****************************************************************
 * read SCD30 sensor values                                      *
 *****************************************************************/
static void fetchSensorSCD30(String &s)
{
	debug_outln_verbose(FPSTR(DBG_TXT_START_READING), FPSTR(SENSORS_SCD30));

	const auto t = scd30.getTemperature();
	const auto h = scd30.getHumidity();
	const auto c = scd30.getCO2();

	if (isnan(h) || isnan(t) || isnan(c))
	{
		last_value_SCD30_T = -128.0;
		last_value_SCD30_H = -1.0;
		last_value_SCD30_CO2 = 0;
		debug_outln_error(F("SCD30 read failed"));
	}
	else
	{
		last_value_SCD30_T = t;
		last_value_SCD30_H = h;
		last_value_SCD30_CO2 = c;
		add_Value2Json(s, F("SCD30_temperature"), FPSTR(DBG_TXT_TEMPERATURE), last_value_SCD30_T);
		add_Value2Json(s, F("SCD30_humidity"), FPSTR(DBG_TXT_HUMIDITY), last_value_SCD30_H);
		add_Value2Json(s, F("SCD30_co2_ppm"), FPSTR(DBG_TXT_CO2PPM), last_value_SCD30_CO2);
	}
	debug_outln_verbose(FPSTR(DBG_TXT_END_READING), FPSTR(SENSORS_SCD30));
	debug_outln_info(FPSTR(DBG_TXT_SEP));
}

// Messbereich des BMP280/BME280 laut Datenblatt: -40...85 °C, 300...1100 hPa,
// 0...100 %. Werte ausserhalb werden wie eine fehlgeschlagene Messung behandelt
// und gehen weder in den Mittelwert noch an einen Server. Die eingefrorenen
// Werte vom 17./18. und 20.10.2026 (-141,86 °C, 591,5 hPa, 100 %) stammten aus
// Uebertragungen ohne Daten; die erkennt seit dem 21.10.2026 schon der Treiber
// (siehe BME280-AUSFALL.md). Diese Pruefung bleibt als zweite Sicherung.
static void bmx280_verwerfe_unplausible(float &t, float &p, float &h)
{
	// Die Feuchte zuerst und fuer sich: Sie stammt aus eigenen Registern, ein
	// unplausibler Wert entwertet Temperatur und Druck deshalb nicht. Sie hier
	// getrennt zu melden haelt ausserdem "nan" aus der Meldung unten heraus, wenn
	// der Sensor ein BMP280 ohne Feuchtemessung ist.
	if (!isnan(h) && (h < 0.0f || h > 100.0f))
	{
		debug_log_status(F("Messung"), String(FPSTR(SENSORS_BME280)),
			String(F("Feuchte unplausibel, verworfen: ")) + String(h, 2) + F(" %"));
		h = NAN;
	}
	if (isnan(t) || isnan(p))
	{
		return;
	}
	const bool plausibel = t >= -40.0f && t <= 85.0f && p >= 30000.0f && p <= 110000.0f;
	if (!plausibel)
	{
		debug_log_status(F("Messung"), String(F("BMP/BME280")),
			String(F("unplausibel, verworfen: T=")) + String(t, 2) + F(" °C, p=") +
			String(p / 100.0f, 2) + F(" hPa"));
		t = p = h = NAN;
	}
}

/*****************************************************************
 * read BMP280/BME280 sensor values                              *
 *****************************************************************/
static void fetchSensorBMX280()
{
	const char *const sensor_name = (bmx280.sensorID() == BME280_SENSOR_ID) ? SENSORS_BME280 : SENSORS_BMP280;
	debug_outln_verbose(FPSTR(DBG_TXT_START_READING), FPSTR(sensor_name));

	bmx280.takeForcedMeasurement();
	auto t = bmx280.readTemperature();
	auto p = bmx280.readPressure();
	auto h = bmx280.readHumidity();
	bmx280_verwerfe_unplausible(t, p, h);
	if (isnan(t) || isnan(p))
	{
		// Messung gescheitert oder unplausibel: Bus freigeben, Sensor neu
		// aufsetzen und einmal neu messen.
		if (bmx280_wiederherstellen(F("Messung gescheitert")))
		{
			bmx280.takeForcedMeasurement();
			delay(10);
			t = bmx280.readTemperature();
			p = bmx280.readPressure();
			h = bmx280.readHumidity();
			bmx280_verwerfe_unplausible(t, p, h);
		}
	}
	if (isnan(t) || isnan(p))
	{
		// Fehlwerte nur setzen, wenn in dieser Periode noch keine Messung gelang -
		// sonst loeschte ein einzelner Aussetzer einen bereits brauchbaren Mittelwert.
		if (avg_n_BMX280 == 0)
		{
			last_value_BMX280_T = -128.0;
			last_value_BMX280_P = -1.0;
			last_value_BME280_H = -1.0;
		}
		debug_outln_error(F("BMP/BME280 read failed"));
	}
	else
	{
		const float t_korr = t + readCorrectionOffset(cfg::temp_correction);
		single_BMX280_T = t_korr;
		single_BMX280_P = p;
		single_BME280_H = isnan(h) ? -1.0f : h;
		avg_sum_BMX280_T += t_korr;
		avg_sum_BMX280_P += p;
		avg_sum_BME280_H += isnan(h) ? 0.0f : h;
		++avg_n_BMX280;
		last_value_BMX280_T = avg_sum_BMX280_T / avg_n_BMX280;
		last_value_BMX280_P = avg_sum_BMX280_P / avg_n_BMX280;
		const String stand = String(F(" (")) + String(avg_n_BMX280) + F("/") +
			String(averaging_count()) + F(")");
		if (bmx280.sensorID() == BME280_SENSOR_ID)
		{
			last_value_BME280_H = avg_sum_BME280_H / avg_n_BMX280;
			debug_log_value(String(FPSTR(SENSORS_BME280)), String(F("Temperatur")) + stand,
				String(single_BMX280_T, 2) + F(" (Mittel ") + String(last_value_BMX280_T, 2) + F(")"), F("°C"));
			debug_log_value(String(FPSTR(SENSORS_BME280)), String(F("Druck")) + stand,
				String(single_BMX280_P / 100.0f, 2) + F(" (Mittel ") +
				String(last_value_BMX280_P / 100.0f, 2) + F(")"), F("hPa"));
			debug_log_value(String(FPSTR(SENSORS_BME280)), String(F("Feuchte")) + stand,
				String(single_BME280_H, 2) + F(" (Mittel ") + String(last_value_BME280_H, 2) + F(")"), F("%"));
		}
		else
		{
			debug_log_value(String(FPSTR(SENSORS_BMP280)), String(F("Druck")) + stand,
				String(single_BMX280_P / 100.0f, 2) + F(" (Mittel ") +
				String(last_value_BMX280_P / 100.0f, 2) + F(")"), F("hPa"));
			debug_log_value(String(FPSTR(SENSORS_BMP280)), String(F("Temperatur")) + stand,
				String(single_BMX280_T, 2) + F(" (Mittel ") + String(last_value_BMX280_T, 2) + F(")"), F("°C"));
		}
	}
	debug_outln_verbose(FPSTR(DBG_TXT_END_READING), FPSTR(sensor_name));
	debug_outln_info(FPSTR(DBG_TXT_SEP));
}

// Gemittelte Werte in den Datensatz schreiben. Ohne gelungene Messung in dieser
// Periode bleibt der Eintrag weg statt einen Fehlwert zu veroeffentlichen.
static void appendBMX280Values(String &s)
{
	if (avg_n_BMX280 == 0)
	{
		return;
	}
	if (bmx280.sensorID() == BME280_SENSOR_ID)
	{
		add_Value2Json(s, F("BME280_temperature"), String(last_value_BMX280_T));
		add_Value2Json(s, F("BME280_pressure"), String(last_value_BMX280_P));
		add_Value2Json(s, F("BME280_humidity"), String(last_value_BME280_H));
	}
	else
	{
		add_Value2Json(s, F("BMP280_pressure"), String(last_value_BMX280_P));
		add_Value2Json(s, F("BMP280_temperature"), String(last_value_BMX280_T));
	}
	debug_log_status(F("Senden"), String(FPSTR((bmx280.sensorID() == BME280_SENSOR_ID) ? SENSORS_BME280 : SENSORS_BMP280)),
		String(F("Mittel aus ")) + String(avg_n_BMX280) + F(" Messungen"));
}

// Aussenluftfeuchte in den Datensatz schreiben (Feld outdoor_humidity, siehe
// aussenfeuchte()). Ohne BME280-Feuchtewert bleibt der Eintrag weg.
static void appendAussenfeuchte(String &s)
{
	bool korrigiert;
	const float rh = aussenfeuchte(korrigiert);
	if (rh < 0.0f)
	{
		return;
	}
	add_Value2Json(s, F("outdoor_humidity"), String(rh));
	debug_log_status(F("Senden"), String(F("Aussenfeuchte")),
		(korrigiert ? String(F("BME280-Dampfdruck bei DHT22-Temperatur: "))
					: String(F("BME280-Wert unveraendert: "))) +
			String(rh, 2) + F(" %"));
}


/*****************************************************************
 * read DS18B20 sensor values                                    *
 *****************************************************************/
static void fetchSensorDS18B20(String &s)
{
	float t;
	debug_outln_verbose(FPSTR(DBG_TXT_START_READING), FPSTR(SENSORS_DS18B20));

	//it's very unlikely (-127: impossible) to get these temperatures in reality. Most times this means that the sensor is currently faulty
	//try 5 times to read the sensor, otherwise fail
	const int MAX_ATTEMPTS = 5;
	int count = 0;
	do
	{
		ds18b20.requestTemperatures();
		//for now, we want to read only the first sensor
		t = ds18b20.getTempCByIndex(0);
		++count;
		debug_outln_info(F("DS18B20 trying...."));
	} while (count < MAX_ATTEMPTS && (isnan(t) || t >= 85.0f || t <= (-127.0f)));

	if (count == MAX_ATTEMPTS)
	{
		last_value_DS18B20_T = -128.0;
		debug_outln_error(F("DS18B20 read failed"));
	}
	else
	{
		last_value_DS18B20_T = t + readCorrectionOffset(cfg::temp_correction);
		add_Value2Json(s, F("DS18B20_temperature"), FPSTR(DBG_TXT_TEMPERATURE), last_value_DS18B20_T);
	}
	debug_outln_verbose(FPSTR(DBG_TXT_END_READING), FPSTR(SENSORS_DS18B20));
	debug_outln_info(FPSTR(DBG_TXT_SEP));
}

/*****************************************************************
 * read SDS011 sensor values                                     *
 *****************************************************************/
static void fetchSensorSDS(String &s)
{
	if (cfg::sending_intervall_ms > (WARMUPTIME_SDS_MS + READINGTIME_SDS_MS) &&
		msSince(starttime) < (cfg::sending_intervall_ms - (WARMUPTIME_SDS_MS + READINGTIME_SDS_MS)))
	{
		if (is_SDS_running)
		{
			is_SDS_running = SDS_cmd(PmSensorCmd::Stop);
		}
	}
	else
	{
		if (!is_SDS_running)
		{
			is_SDS_running = SDS_cmd(PmSensorCmd::Start);
			SDS_waiting_for = SDS_REPLY_HDR;
		}

		while (serialSDS.available() >= SDS_waiting_for)
		{
			const uint8_t constexpr hdr_measurement[2] = {0xAA, 0xC0};
			uint8_t data[8];

			switch (SDS_waiting_for)
			{
			case SDS_REPLY_HDR:
				if (serialSDS.find(hdr_measurement, sizeof(hdr_measurement)))
					SDS_waiting_for = SDS_REPLY_BODY;
				break;
			case SDS_REPLY_BODY:
				debug_outln_verbose(FPSTR(DBG_TXT_START_READING), FPSTR(SENSORS_SDS011));
				if (serialSDS.readBytes(data, sizeof(data)) == sizeof(data) && SDS_checksum_valid(data))
				{
					uint32_t pm25_serial = data[0] | (data[1] << 8);
					uint32_t pm10_serial = data[2] | (data[3] << 8);

					if (msSince(starttime) > (cfg::sending_intervall_ms - READINGTIME_SDS_MS))
					{
						sds_pm10_sum += pm10_serial;
						sds_pm25_sum += pm25_serial;
						UPDATE_MIN_MAX(sds_pm10_min, sds_pm10_max, pm10_serial);
						UPDATE_MIN_MAX(sds_pm25_min, sds_pm25_max, pm25_serial);
						debug_outln_verbose(F("PM10 (sec.) : "), String(pm10_serial / 10.0f));
						debug_outln_verbose(F("PM2.5 (sec.): "), String(pm25_serial / 10.0f));
						sds_val_count++;
					}
				}
				debug_outln_verbose(FPSTR(DBG_TXT_END_READING), FPSTR(SENSORS_SDS011));
				SDS_waiting_for = SDS_REPLY_HDR;
				break;
			}
		}
	}
	if (send_now)
	{
		last_value_SDS_P1 = -1;
		last_value_SDS_P2 = -1;
		if (sds_val_count > 2)
		{
			sds_pm10_sum = sds_pm10_sum - sds_pm10_min - sds_pm10_max;
			sds_pm25_sum = sds_pm25_sum - sds_pm25_min - sds_pm25_max;
			sds_val_count = sds_val_count - 2;
		}
		if (sds_val_count > 0)
		{
			last_value_SDS_P1 = float(sds_pm10_sum) / (sds_val_count * 10.0f);
			last_value_SDS_P2 = float(sds_pm25_sum) / (sds_val_count * 10.0f);
			add_Value2Json(s, F("SDS_P1"), String(last_value_SDS_P1));
			add_Value2Json(s, F("SDS_P2"), String(last_value_SDS_P2));
			debug_log_value(FPSTR(SENSORS_SDS011), F("PM10"), String(last_value_SDS_P1), F("µg/m³"));
			debug_log_value(FPSTR(SENSORS_SDS011), F("PM2.5"), String(last_value_SDS_P2), F("µg/m³"));
			debug_outln_info(FPSTR(DBG_TXT_SEP));
			if (sds_val_count < 3)
			{
				SDS_error_count++;
			}
		}
		else
		{
			SDS_error_count++;
		}
		sds_pm10_sum = 0;
		sds_pm25_sum = 0;
		sds_val_count = 0;
		sds_pm10_max = 0;
		sds_pm10_min = 20000;
		sds_pm25_max = 0;
		sds_pm25_min = 20000;
		if ((cfg::sending_intervall_ms > (WARMUPTIME_SDS_MS + READINGTIME_SDS_MS)))
		{

			if (is_SDS_running)
			{
				is_SDS_running = SDS_cmd(PmSensorCmd::Stop);
			}
		}
	}
}

/*****************************************************************
 * read Plantronic PM sensor sensor values                       *
 *****************************************************************/
static __noinline void fetchSensorPMS(String &s)
{
	char buffer;
	int value;
	int len = 0;
	int pm1_serial = 0;
	int pm10_serial = 0;
	int pm25_serial = 0;
	int checksum_is = 0;
	int checksum_should = 0;
	bool checksum_ok = false;
	int frame_len = 24; // min. frame length

	debug_outln_verbose(FPSTR(DBG_TXT_START_READING), FPSTR(SENSORS_PMSx003));
	if (msSince(starttime) < (cfg::sending_intervall_ms - (WARMUPTIME_SDS_MS + READINGTIME_SDS_MS)))
	{
		if (is_PMS_running)
		{
			is_PMS_running = PMS_cmd(PmSensorCmd::Stop);
		}
	}
	else
	{
		if (!is_PMS_running)
		{
			is_PMS_running = PMS_cmd(PmSensorCmd::Start);
		}

		while (serialSDS.available() > 0)
		{
			buffer = serialSDS.read();
			debug_outln(String(len) + " - " + String(buffer, DEC) + " - " + String(buffer, HEX) + " - " + int(buffer) + " .", DEBUG_MAX_INFO);
			//			"aa" = 170, "ab" = 171, "c0" = 192
			value = int(buffer);
			switch (len)
			{
			case 0:
				if (value != 66)
				{
					len = -1;
				};
				break;
			case 1:
				if (value != 77)
				{
					len = -1;
				};
				break;
			case 2:
				checksum_is = value;
				break;
			case 3:
				frame_len = value + 4;
				break;
			case 10:
				pm1_serial += (value << 8);
				break;
			case 11:
				pm1_serial += value;
				break;
			case 12:
				pm25_serial = (value << 8);
				break;
			case 13:
				pm25_serial += value;
				break;
			case 14:
				pm10_serial = (value << 8);
				break;
			case 15:
				pm10_serial += value;
				break;
			case 22:
				if (frame_len == 24)
				{
					checksum_should = (value << 8);
				};
				break;
			case 23:
				if (frame_len == 24)
				{
					checksum_should += value;
				};
				break;
			case 30:
				checksum_should = (value << 8);
				break;
			case 31:
				checksum_should += value;
				break;
			}
			if ((len > 2) && (len < (frame_len - 2)))
			{
				checksum_is += value;
			}
			len++;
			if (len == frame_len)
			{
				debug_outln_verbose(FPSTR(DBG_TXT_CHECKSUM_IS), String(checksum_is + 143));
				debug_outln_verbose(FPSTR(DBG_TXT_CHECKSUM_SHOULD), String(checksum_should));
				if (checksum_should == (checksum_is + 143))
				{
					checksum_ok = true;
				}
				else
				{
					len = 0;
				};
				if (checksum_ok && (msSince(starttime) > (cfg::sending_intervall_ms - READINGTIME_SDS_MS)))
				{
					if ((!isnan(pm1_serial)) && (!isnan(pm10_serial)) && (!isnan(pm25_serial)))
					{
						pms_pm1_sum += pm1_serial;
						pms_pm10_sum += pm10_serial;
						pms_pm25_sum += pm25_serial;
						UPDATE_MIN_MAX(pms_pm1_min, pms_pm1_max, pm1_serial);
						UPDATE_MIN_MAX(pms_pm25_min, pms_pm25_max, pm25_serial);
						UPDATE_MIN_MAX(pms_pm10_min, pms_pm10_max, pm10_serial);
						debug_outln_verbose(F("PM1 (sec.): "), String(pm1_serial));
						debug_outln_verbose(F("PM2.5 (sec.): "), String(pm25_serial));
						debug_outln_verbose(F("PM10 (sec.) : "), String(pm10_serial));
						pms_val_count++;
					}
					len = 0;
					checksum_ok = false;
					pm1_serial = 0;
					pm10_serial = 0;
					pm25_serial = 0;
					checksum_is = 0;
				}
			}
			yield();
		}
	}

	if (send_now)
	{
		last_value_PMS_P0 = -1;
		last_value_PMS_P1 = -1;
		last_value_PMS_P2 = -1;
		if (pms_val_count > 2)
		{
			pms_pm1_sum = pms_pm1_sum - pms_pm1_min - pms_pm1_max;
			pms_pm10_sum = pms_pm10_sum - pms_pm10_min - pms_pm10_max;
			pms_pm25_sum = pms_pm25_sum - pms_pm25_min - pms_pm25_max;
			pms_val_count = pms_val_count - 2;
		}
		if (pms_val_count > 0)
		{
			last_value_PMS_P0 = float(pms_pm1_sum) / float(pms_val_count);
			last_value_PMS_P1 = float(pms_pm10_sum) / float(pms_val_count);
			last_value_PMS_P2 = float(pms_pm25_sum) / float(pms_val_count);
			add_Value2Json(s, F("PMS_P0"), F("PM1:   "), last_value_PMS_P0);
			add_Value2Json(s, F("PMS_P1"), F("PM10:  "), last_value_PMS_P1);
			add_Value2Json(s, F("PMS_P2"), F("PM2.5: "), last_value_PMS_P2);
			debug_outln_info(FPSTR(DBG_TXT_SEP));
		}
		pms_pm1_sum = 0;
		pms_pm10_sum = 0;
		pms_pm25_sum = 0;
		pms_val_count = 0;
		pms_pm1_max = 0;
		pms_pm1_min = 20000;
		pms_pm10_max = 0;
		pms_pm10_min = 20000;
		pms_pm25_max = 0;
		pms_pm25_min = 20000;
		if (cfg::sending_intervall_ms > (WARMUPTIME_SDS_MS + READINGTIME_SDS_MS))
		{
			is_PMS_running = PMS_cmd(PmSensorCmd::Stop);
		}
	}

	debug_outln_verbose(FPSTR(DBG_TXT_END_READING), FPSTR(SENSORS_PMSx003));
}

/*****************************************************************
 * read Honeywell PM sensor sensor values                        *
 *****************************************************************/
static __noinline void fetchSensorHPM(String &s)
{
	char buffer;
	int value;
	int len = 0;
	int pm10_serial = 0;
	int pm25_serial = 0;
	int checksum_is = 0;
	int checksum_should = 0;
	bool checksum_ok = false;

	debug_outln_verbose(FPSTR(DBG_TXT_START_READING), FPSTR(SENSORS_HPM));
	if (msSince(starttime) < (cfg::sending_intervall_ms - (WARMUPTIME_SDS_MS + READINGTIME_SDS_MS)))
	{
		if (is_HPM_running)
		{
			is_HPM_running = HPM_cmd(PmSensorCmd::Stop);
		}
	}
	else
	{
		if (!is_HPM_running)
		{
			is_HPM_running = HPM_cmd(PmSensorCmd::Start);
		}

		while (serialSDS.available() > 0)
		{
			buffer = serialSDS.read();
			debug_outln(String(len) + " - " + String(buffer, DEC) + " - " + String(buffer, HEX) + " - " + int(buffer) + " .", DEBUG_MAX_INFO);
			//			"aa" = 170, "ab" = 171, "c0" = 192
			value = int(buffer);
			switch (len)
			{
			case 0:
				if (value != 66)
				{
					len = -1;
				};
				break;
			case 1:
				if (value != 77)
				{
					len = -1;
				};
				break;
			case 2:
				checksum_is = value;
				break;
			case 6:
				pm25_serial += (value << 8);
				break;
			case 7:
				pm25_serial += value;
				break;
			case 8:
				pm10_serial = (value << 8);
				break;
			case 9:
				pm10_serial += value;
				break;
			case 30:
				checksum_should = (value << 8);
				break;
			case 31:
				checksum_should += value;
				break;
			}
			if (len > 2 && len < 30)
			{
				checksum_is += value;
			}
			len++;
			if (len == 32)
			{
				debug_outln_verbose(FPSTR(DBG_TXT_CHECKSUM_IS), String(checksum_is + 143));
				debug_outln_verbose(FPSTR(DBG_TXT_CHECKSUM_SHOULD), String(checksum_should));
				if (checksum_should == (checksum_is + 143))
				{
					checksum_ok = true;
				}
				else
				{
					len = 0;
				};
				if (checksum_ok && (long(msSince(starttime)) > (long(cfg::sending_intervall_ms) - long(READINGTIME_SDS_MS))))
				{
					if ((!isnan(pm10_serial)) && (!isnan(pm25_serial)))
					{
						hpm_pm10_sum += pm10_serial;
						hpm_pm25_sum += pm25_serial;
						UPDATE_MIN_MAX(hpm_pm10_min, hpm_pm10_max, pm10_serial);
						UPDATE_MIN_MAX(hpm_pm25_min, hpm_pm25_max, pm25_serial);
						debug_outln_verbose(F("PM2.5 (sec.): "), String(pm25_serial));
						debug_outln_verbose(F("PM10 (sec.) : "), String(pm10_serial));
						hpm_val_count++;
					}
					len = 0;
					checksum_ok = false;
					pm10_serial = 0;
					pm25_serial = 0;
					checksum_is = 0;
				}
			}
			yield();
		}
	}
	if (send_now)
	{
		last_value_HPM_P1 = -1.0f;
		last_value_HPM_P2 = -1.0f;
		if (hpm_val_count > 2)
		{
			hpm_pm10_sum = hpm_pm10_sum - hpm_pm10_min - hpm_pm10_max;
			hpm_pm25_sum = hpm_pm25_sum - hpm_pm25_min - hpm_pm25_max;
			hpm_val_count = hpm_val_count - 2;
		}
		if (hpm_val_count > 0)
		{
			last_value_HPM_P1 = float(hpm_pm10_sum) / float(hpm_val_count);
			last_value_HPM_P2 = float(hpm_pm25_sum) / float(hpm_val_count);
			add_Value2Json(s, F("HPM_P1"), F("PM2.5: "), last_value_HPM_P1);
			add_Value2Json(s, F("HPM_P2"), F("PM10:  "), last_value_HPM_P2);
			debug_outln_info(FPSTR(DBG_TXT_SEP));
		}
		hpm_pm10_sum = 0;
		hpm_pm25_sum = 0;
		hpm_val_count = 0;
		hpm_pm10_max = 0;
		hpm_pm10_min = 20000;
		hpm_pm25_max = 0;
		hpm_pm25_min = 20000;
		if (cfg::sending_intervall_ms > (WARMUPTIME_SDS_MS + READINGTIME_SDS_MS))
		{
			is_HPM_running = HPM_cmd(PmSensorCmd::Stop);
		}
	}

	debug_outln_verbose(FPSTR(DBG_TXT_END_READING), FPSTR(SENSORS_HPM));
}

/*****************************************************************
 * read Tera Sensor Next PM sensor sensor values                 *
 *****************************************************************/

static void fetchSensorNPM(String &s)
{

	debug_outln_verbose(FPSTR(DBG_TXT_START_READING), FPSTR(SENSORS_NPM));
	if (cfg::sending_intervall_ms > (WARMUPTIME_NPM_MS + READINGTIME_NPM_MS) && msSince(starttime) < (cfg::sending_intervall_ms - (WARMUPTIME_NPM_MS + READINGTIME_NPM_MS)))
	{
		if (is_NPM_running && !cfg::npm_fulltime)
		{
			debug_outln_info(F("Change NPM to stop..."));
			is_NPM_running = NPM_start_stop();
		}
	}
	else
	{
		if (!is_NPM_running && !cfg::npm_fulltime)
		{
			debug_outln_info(F("Change NPM to start..."));
			is_NPM_running = NPM_start_stop();
			NPM_waiting_for_16 = NPM_REPLY_HEADER_16;
		}

		if (is_NPM_running && cfg::npm_fulltime)
		{
				NPM_waiting_for_16 = NPM_REPLY_HEADER_16;
		}

	
		if (msSince(starttime) > (cfg::sending_intervall_ms - READINGTIME_NPM_MS))
		{ //DIMINUER LE READING TIME

			debug_outln_info(F("Concentration NPM..."));
			NPM_cmd(PmSensorCmd2::Concentration);
			while (!serialNPM.available())
			{
				debug_outln("Wait for Serial...", DEBUG_MAX_INFO);
			}

			while (serialNPM.available() >= NPM_waiting_for_16)
			{
				const uint8_t constexpr header[2] = {0x81, 0x11};
				uint8_t state[1];
				uint8_t data[12];
				uint8_t checksum[1];
				uint8_t test[16];
				uint16_t N1_serial = 0;
				uint16_t N25_serial = 0;
				uint16_t N10_serial = 0;
				uint16_t pm1_serial = 0;
				uint16_t pm25_serial = 0;
				uint16_t pm10_serial = 0;

				switch (NPM_waiting_for_16)
				{
				case NPM_REPLY_HEADER_16:
					if (serialNPM.find(header, sizeof(header)))
						NPM_waiting_for_16 = NPM_REPLY_STATE_16;
					break;
				case NPM_REPLY_STATE_16:
					serialNPM.readBytes(state, sizeof(state));
					current_state_npm = NPM_state(state[0]);
					NPM_waiting_for_16 = NPM_REPLY_BODY_16;
					break;
				case NPM_REPLY_BODY_16:
					if (serialNPM.readBytes(data, sizeof(data)) == sizeof(data))
					{
						NPM_data_reader(data, 12);
						N1_serial = word(data[0], data[1]);
						N25_serial = word(data[2], data[3]);
						N10_serial = word(data[4], data[5]);

						pm1_serial = word(data[6], data[7]);
						pm25_serial = word(data[8], data[9]);
						pm10_serial = word(data[10], data[11]);

						debug_outln_info(F("Next PM Measure..."));

						debug_outln_verbose(F("PM1 (μg/m3) : "), String(pm1_serial / 10.0f));
						debug_outln_verbose(F("PM2.5 (μg/m3): "), String(pm25_serial / 10.0f));
						debug_outln_verbose(F("PM10 (μg/m3) : "), String(pm10_serial / 10.0f));

						debug_outln_verbose(F("PM1 (pcs/L) : "), String(N1_serial));
						debug_outln_verbose(F("PM2.5 (pcs/L): "), String(N25_serial));
						debug_outln_verbose(F("PM10 (pcs/L) : "), String(N10_serial));
					}
					NPM_waiting_for_16 = NPM_REPLY_CHECKSUM_16;
					break;
				case NPM_REPLY_CHECKSUM_16:
					serialNPM.readBytes(checksum, sizeof(checksum));
					memcpy(test, header, sizeof(header));
					memcpy(&test[sizeof(header)], state, sizeof(state));
					memcpy(&test[sizeof(header) + sizeof(state)], data, sizeof(data));
					memcpy(&test[sizeof(header) + sizeof(state) + sizeof(data)], checksum, sizeof(checksum));
					NPM_data_reader(test, 16);
					if (NPM_checksum_valid_16(test))
					{
							debug_outln_info(F("Checksum OK..."));
													npm_pm1_sum += pm1_serial;
						npm_pm25_sum += pm25_serial;
						npm_pm10_sum += pm10_serial;

						npm_pm1_sum_pcs += N1_serial;
						npm_pm25_sum_pcs += N25_serial;
						npm_pm10_sum_pcs += N10_serial;

						UPDATE_MIN_MAX(npm_pm1_min, npm_pm1_max, pm1_serial);
						UPDATE_MIN_MAX(npm_pm25_min, npm_pm25_max, pm25_serial);
						UPDATE_MIN_MAX(npm_pm10_min, npm_pm10_max, pm10_serial);

						UPDATE_MIN_MAX(npm_pm1_min_pcs, npm_pm1_max_pcs, N1_serial);
						UPDATE_MIN_MAX(npm_pm25_min_pcs, npm_pm25_max_pcs, N25_serial);
						UPDATE_MIN_MAX(npm_pm10_min_pcs, npm_pm10_max_pcs, N10_serial);

						npm_val_count++;
						debug_outln(String(npm_val_count), DEBUG_MAX_INFO);
					}
					NPM_waiting_for_16 = NPM_REPLY_HEADER_16;
					break;
				}
			}
		}
	}

	if (send_now)
	{
		last_value_NPM_P0 = -1.0f;
		last_value_NPM_P1 = -1.0f;
		last_value_NPM_P2 = -1.0f;
		last_value_NPM_N1 = -1.0f;
		last_value_NPM_N10 = -1.0f;
		last_value_NPM_N25 = -1.0f;

		if (npm_val_count > 2)
		{
			npm_pm1_sum = npm_pm1_sum - npm_pm1_min - npm_pm1_max;
			npm_pm10_sum = npm_pm10_sum - npm_pm10_min - npm_pm10_max;
			npm_pm25_sum = npm_pm25_sum - npm_pm25_min - npm_pm25_max;
			npm_pm1_sum_pcs = npm_pm1_sum_pcs - npm_pm1_min_pcs - npm_pm1_max_pcs;
			npm_pm10_sum_pcs = npm_pm10_sum_pcs - npm_pm10_min_pcs - npm_pm10_max_pcs;
			npm_pm25_sum_pcs = npm_pm25_sum_pcs - npm_pm25_min_pcs - npm_pm25_max_pcs;
			npm_val_count = npm_val_count - 2;
		}
		if (npm_val_count > 0)
		{
			last_value_NPM_P0 = float(npm_pm1_sum) / (npm_val_count * 10.0f);
			last_value_NPM_P1 = float(npm_pm10_sum) / (npm_val_count * 10.0f);
			last_value_NPM_P2 = float(npm_pm25_sum) / (npm_val_count * 10.0f);

			last_value_NPM_N1 = float(npm_pm1_sum_pcs) / (npm_val_count * 1000.0f);
			last_value_NPM_N10 = float(npm_pm10_sum_pcs) / (npm_val_count * 1000.0f);
			last_value_NPM_N25 = float(npm_pm25_sum_pcs) / (npm_val_count * 1000.0f);

			add_Value2Json(s, F("NPM_P0"), F("PM1: "), last_value_NPM_P0);
			add_Value2Json(s, F("NPM_P1"), F("PM10:  "), last_value_NPM_P1);
			add_Value2Json(s, F("NPM_P2"), F("PM2.5: "), last_value_NPM_P2);

			add_Value2Json(s, F("NPM_N1"), F("NC1.0: "), last_value_NPM_N1);
			add_Value2Json(s, F("NPM_N10"), F("NC10:  "), last_value_NPM_N10);
			add_Value2Json(s, F("NPM_N25"), F("NC2.5: "), last_value_NPM_N25);

			debug_outln_info(FPSTR(DBG_TXT_SEP));
			if (npm_val_count < 3)
			{
				NPM_error_count++;
			}
		}
		else
		{
			NPM_error_count++;
		}

		npm_pm1_sum = 0;
		npm_pm10_sum = 0;
		npm_pm25_sum = 0;

		npm_val_count = 0;

		npm_pm1_max = 0;
		npm_pm1_min = 20000;
		npm_pm10_max = 0;
		npm_pm10_min = 20000;
		npm_pm25_max = 0;
		npm_pm25_min = 20000;

		npm_pm1_sum_pcs = 0;
		npm_pm10_sum_pcs = 0;
		npm_pm25_sum_pcs = 0;

		npm_pm1_max_pcs = 0;
		npm_pm1_min_pcs = 60000;
		npm_pm10_max_pcs = 0;
		npm_pm10_min_pcs = 60000;
		npm_pm25_max_pcs = 0;
		npm_pm25_min_pcs = 60000;

		if (cfg::sending_intervall_ms > (WARMUPTIME_NPM_MS + READINGTIME_NPM_MS))
		{
			debug_outln_info(F("Temperature and humidity in NPM after measure..."));
			current_th_npm = NPM_temp_humi();
			if (is_NPM_running && !cfg::npm_fulltime)
			{
				debug_outln_info(F("Change NPM to stop after measure..."));
				is_NPM_running = NPM_start_stop();
			}
		}
	}

	debug_outln_verbose(FPSTR(DBG_TXT_END_READING), FPSTR(SENSORS_NPM));
}


/*****************************************************************
 * read Piera Systems IPS-7100 sensor sensor values                 *
 *****************************************************************/

static void fetchSensorIPS(String &s)
{
	debug_outln_verbose(FPSTR(DBG_TXT_START_READING), FPSTR(SENSORS_IPS));

			while (serialIPS.available() > 0)
			{
				serialIPS.read();				
			}


	if (cfg::sending_intervall_ms > (WARMUPTIME_IPS_MS + READINGTIME_IPS_MS) && msSince(starttime) < (cfg::sending_intervall_ms - (WARMUPTIME_IPS_MS + READINGTIME_IPS_MS)))
	{
		if (is_IPS_running)
		{
			debug_outln_info(F("Change IPS to stop..."));
			IPS_cmd(PmSensorCmd3::Stop);
			is_IPS_running = false;
		}
	}
	else
	{
		if (!is_IPS_running)
		{
			debug_outln_info(F("Change IPS to start..."));
			IPS_cmd(PmSensorCmd3::Start);
			is_IPS_running = true;
		}

		//VIDER LE BUFFER DU START?
	
		if (msSince(starttime) > (cfg::sending_intervall_ms - READINGTIME_IPS_MS))
		{ //DIMINUER LE READING TIME

			debug_outln_info(F("Concentration IPS..."));
			String serial_data;
			//String serial_data2;

			// while (Serial.available() > 0) {
			// 	Serial.read();
			// }

			IPS_cmd(PmSensorCmd3::Get);

			if (serialIPS.available() > 0)
			{
				serial_data = serialIPS.readString();				
			}
		 

			// while (serialIPS.available() > 0)
			// {
			// 	serialIPS.read();				
			// }

		 Debug.println(serial_data);

// 		if(serial_data.length()>240){


	int index1 = serial_data.indexOf("PC0.1,");
	int index2 = serial_data.indexOf(",PC0.3,");
	int index3 = serial_data.indexOf(",PC0.5,");
	int index4 = serial_data.indexOf(",PC1.0,");
	int index5 = serial_data.indexOf(",PC2.5,");
	int index6 = serial_data.indexOf(",PC5.0,");
	int index7 = serial_data.indexOf(",PC10,");
	int index8 = serial_data.indexOf(",PM0.1,");
	int index9 = serial_data.indexOf(",PM0.3,");
	int index10 = serial_data.indexOf(",PM0.5,");
	int index11 = serial_data.indexOf(",PM1.0,");
	int index12 = serial_data.indexOf(",PM2.5,");
	int index13 = serial_data.indexOf(",PM5.0,");
	int index14 = serial_data.indexOf(",PM10,");
	int index15 = serial_data.indexOf(",IPS");	

	String N01_serial = serial_data.substring(index1+6,index2);
	String N03_serial = serial_data.substring(index2+7,index3);
	String N05_serial = serial_data.substring(index3+7,index4);
	String N1_serial = serial_data.substring(index4+7,index5);
	String N25_serial = serial_data.substring(index5+7,index6);
	String N5_serial = serial_data.substring(index6+7,index7);
	String N10_serial = serial_data.substring(index7+6,index8);

	String pm01_serial = serial_data.substring(index8+7,index9-6);
	String pm03_serial = serial_data.substring(index9+7,index10-6);
	String pm05_serial = serial_data.substring(index10+7,index11-6);
	String pm1_serial = serial_data.substring(index11+7,index12-6);
	String pm25_serial = serial_data.substring(index12+7,index13-6);
	String pm5_serial = serial_data.substring(index13+7,index14-6);
	String pm10_serial = serial_data.substring(index14+6,index15-6);

	debug_outln_verbose(F("PM0.1 (μg/m3) : "), pm01_serial);
	debug_outln_verbose(F("PM0.3 (μg/m3): "), pm03_serial);
	debug_outln_verbose(F("PM0.5 (μg/m3) : "), pm05_serial);
	debug_outln_verbose(F("PM1 (μg/m3) : "), pm1_serial);
	debug_outln_verbose(F("PM2.5 (μg/m3): "), pm25_serial);
	debug_outln_verbose(F("PM5 (μg/m3) : "), pm5_serial);
	debug_outln_verbose(F("PM10 (μg/m3) : "), pm10_serial);

	debug_outln_verbose(F("PM0.1 (pcs/L) : "), N01_serial);
	debug_outln_verbose(F("PM0.3 (pcs/L): "), N03_serial);
	debug_outln_verbose(F("PM0.5(pcs/L) : "), N05_serial);
	debug_outln_verbose(F("PM1 (pcs/L) : "), N1_serial);
	debug_outln_verbose(F("PM2.5 (pcs/L): "), N25_serial);
	debug_outln_verbose(F("PM5 (pcs/L) : "), N5_serial);
	debug_outln_verbose(F("PM10 (pcs/L) : "), N10_serial);

	ips_pm01_sum += pm01_serial.toFloat();
	ips_pm03_sum += pm03_serial.toFloat();
	ips_pm05_sum += pm05_serial.toFloat();
	ips_pm1_sum += pm1_serial.toFloat();
	ips_pm25_sum += pm25_serial.toFloat();
	ips_pm5_sum += pm5_serial.toFloat();
	ips_pm10_sum += pm10_serial.toFloat();

	//char *ptr;

    // SI EXCEPTION 28 DECLENCHÈE FLASHER SUR AUTRE PRISE USB.

	ips_pm01_sum_pcs += strtoul(N01_serial.c_str(),NULL,10);
	ips_pm03_sum_pcs += strtoul(N03_serial.c_str(),NULL,10);
	ips_pm05_sum_pcs += strtoul(N05_serial.c_str(),NULL,10);
	ips_pm1_sum_pcs += strtoul(N1_serial.c_str(),NULL,10);
	ips_pm25_sum_pcs += strtoul(N25_serial.c_str(),NULL,10);
	ips_pm5_sum_pcs += strtoul(N5_serial.c_str(),NULL,10);
	ips_pm10_sum_pcs += strtoul(N10_serial.c_str(),NULL,10);

	UPDATE_MIN_MAX(ips_pm01_min, ips_pm01_max, pm01_serial.toFloat());
	UPDATE_MIN_MAX(ips_pm03_min, ips_pm03_max, pm03_serial.toFloat());
	UPDATE_MIN_MAX(ips_pm05_min, ips_pm05_max, pm05_serial.toFloat());
	UPDATE_MIN_MAX(ips_pm1_min, ips_pm1_max, pm1_serial.toFloat());
	UPDATE_MIN_MAX(ips_pm25_min, ips_pm25_max, pm25_serial.toFloat());
	UPDATE_MIN_MAX(ips_pm5_min, ips_pm5_max, pm5_serial.toFloat());
	UPDATE_MIN_MAX(ips_pm10_min, ips_pm10_max, pm10_serial.toFloat());
	
	UPDATE_MIN_MAX(ips_pm01_min_pcs, ips_pm01_max_pcs, strtoul(N01_serial.c_str(),NULL,10));
	UPDATE_MIN_MAX(ips_pm03_min_pcs, ips_pm03_max_pcs, strtoul(N03_serial.c_str(),NULL,10));
	UPDATE_MIN_MAX(ips_pm05_min_pcs, ips_pm05_max_pcs, strtoul(N05_serial.c_str(),NULL,10));
	UPDATE_MIN_MAX(ips_pm1_min_pcs, ips_pm1_max_pcs, strtoul(N1_serial.c_str(),NULL,10));
	UPDATE_MIN_MAX(ips_pm25_min_pcs, ips_pm25_max_pcs, strtoul(N25_serial.c_str(),NULL,10));
	UPDATE_MIN_MAX(ips_pm5_min_pcs, ips_pm5_max_pcs, strtoul(N5_serial.c_str(),NULL,10));
	UPDATE_MIN_MAX(ips_pm10_min_pcs, ips_pm10_max_pcs, strtoul(N10_serial.c_str(),NULL,10));

	debug_outln_info(F("IPS Measure..."));
	ips_val_count++;
	debug_outln(String(ips_val_count), DEBUG_MAX_INFO);
	}
}

	if (send_now)
	{

		last_value_IPS_P0 = -1.0; //PM1
		last_value_IPS_P1 = -1.0; //PM10
		last_value_IPS_P2 = -1.0; //PM2.5
		last_value_IPS_P01 = -1.0; //PM0.1
		last_value_IPS_P03 = -1.0; //PM0.3
		last_value_IPS_P05 = -1.0; //PM0.5
		last_value_IPS_P5 = -1.0; //PM5
		last_value_IPS_N1 = -1.0;
		last_value_IPS_N10 = -1.0;
		last_value_IPS_N25 = -1.0;
		last_value_IPS_N01 = -1.0;
		last_value_IPS_N03 = -1.0;
		last_value_IPS_N05 = -1.0;
		last_value_IPS_N5 = -1.0;

		if (ips_val_count > 2)
		{
			ips_pm01_sum = ips_pm01_sum - ips_pm01_min - ips_pm01_max;
			ips_pm03_sum = ips_pm03_sum - ips_pm03_min - ips_pm03_max;
			ips_pm05_sum = ips_pm05_sum - ips_pm05_min - ips_pm05_max;
			ips_pm1_sum = ips_pm1_sum - ips_pm1_min - ips_pm1_max;
			ips_pm25_sum = ips_pm25_sum - ips_pm25_min - ips_pm25_max;
			ips_pm5_sum = ips_pm5_sum - ips_pm5_min - ips_pm5_max;
			ips_pm10_sum = ips_pm10_sum - ips_pm10_min - ips_pm10_max;

			ips_pm01_sum_pcs = ips_pm01_sum_pcs - ips_pm01_min_pcs - ips_pm01_max_pcs;
			ips_pm03_sum_pcs = ips_pm03_sum_pcs - ips_pm03_min_pcs - ips_pm03_max_pcs;
			ips_pm05_sum_pcs = ips_pm05_sum_pcs - ips_pm05_min_pcs - ips_pm05_max_pcs;
			ips_pm1_sum_pcs = ips_pm1_sum_pcs - ips_pm1_min_pcs - ips_pm1_max_pcs;
			ips_pm25_sum_pcs = ips_pm25_sum_pcs - ips_pm25_min_pcs - ips_pm25_max_pcs;
			ips_pm5_sum_pcs = ips_pm5_sum_pcs - ips_pm5_min_pcs - ips_pm5_max_pcs;
			ips_pm10_sum_pcs = ips_pm10_sum_pcs - ips_pm10_min_pcs - ips_pm10_max_pcs;

			ips_val_count = ips_val_count - 2;
		}
		if (ips_val_count > 0)
		{
			last_value_IPS_P0 = float(ips_pm1_sum) / (ips_val_count);
			last_value_IPS_P1 = float(ips_pm10_sum) / (ips_val_count);
			last_value_IPS_P2 = float(ips_pm25_sum) / (ips_val_count);
			last_value_IPS_P01 = float(ips_pm01_sum) / (ips_val_count);
			last_value_IPS_P03 = float(ips_pm03_sum) / (ips_val_count);
			last_value_IPS_P05 = float(ips_pm05_sum) / (ips_val_count);
			last_value_IPS_P5 = float(ips_pm5_sum) / (ips_val_count);

			last_value_IPS_N1 = float(ips_pm1_sum_pcs) / (ips_val_count * 1000.0f);
			last_value_IPS_N10 = float(ips_pm10_sum_pcs) / (ips_val_count * 1000.0f);
			last_value_IPS_N25 = float(ips_pm25_sum_pcs) / (ips_val_count * 1000.0f);
			last_value_IPS_N01 = float(ips_pm01_sum_pcs) / (ips_val_count * 1000.0f);
			last_value_IPS_N03 = float(ips_pm03_sum_pcs) / (ips_val_count * 1000.0f);
			last_value_IPS_N05 = float(ips_pm05_sum_pcs) / (ips_val_count * 1000.0f);
			last_value_IPS_N5 = float(ips_pm5_sum_pcs) / (ips_val_count * 1000.0f);

			add_Value2Json(s, F("IPS_P0"), F("PM1: "), last_value_IPS_P0);
			add_Value2Json(s, F("IPS_P1"), F("PM10:  "), last_value_IPS_P1);
			add_Value2Json(s, F("IPS_P2"), F("PM2.5: "), last_value_IPS_P2);
			add_Value2Json(s, F("IPS_P01"), F("PM0.1: "), last_value_IPS_P01);
			add_Value2Json(s, F("IPS_P03"), F("PM0.3:  "), last_value_IPS_P03);
			add_Value2Json(s, F("IPS_P05"), F("PM0.5: "), last_value_IPS_P05);
			add_Value2Json(s, F("IPS_P5"), F("PM5: "), last_value_IPS_P5);

			add_Value2Json(s, F("IPS_N1"), F("NC1.0: "), last_value_IPS_N1);
			add_Value2Json(s, F("IPS_N10"), F("NC10:  "), last_value_IPS_N10);
			add_Value2Json(s, F("IPS_N25"), F("NC2.5: "), last_value_IPS_N25);
			add_Value2Json(s, F("IPS_N01"), F("NC0.1: "), last_value_IPS_N01);
			add_Value2Json(s, F("IPS_N03"), F("NC0.3:  "), last_value_IPS_N03);
			add_Value2Json(s, F("IPS_N05"), F("NC0.5: "), last_value_IPS_N05);
			add_Value2Json(s, F("IPS_N5"), F("NC5: "), last_value_IPS_N5);


			debug_outln_info(FPSTR(DBG_TXT_SEP));
			if (ips_val_count < 3)
			{
				IPS_error_count++;
			}
		}
		else
		{
			IPS_error_count++;
		}

		ips_pm01_sum = 0;
		ips_pm03_sum = 0;
		ips_pm05_sum = 0;
		ips_pm1_sum = 0;
		ips_pm25_sum = 0;
		ips_pm5_sum = 0;
		ips_pm10_sum = 0;

		ips_val_count = 0;

		ips_pm01_max = 0;
		ips_pm01_min = 200;
		ips_pm03_max = 0;
		ips_pm03_min = 200;
		ips_pm05_max = 0;
		ips_pm05_min = 200;
		ips_pm1_max = 0;
		ips_pm1_min = 200;
		ips_pm25_max = 0;
		ips_pm25_min = 200;
		ips_pm5_max = 0;
		ips_pm5_min = 200;
		ips_pm10_max = 0;
		ips_pm10_min = 200;

		ips_pm01_sum_pcs = 0;
		ips_pm03_sum_pcs = 0;
		ips_pm05_sum_pcs = 0;
		ips_pm1_sum_pcs = 0;
		ips_pm25_sum_pcs = 0;
		ips_pm5_sum_pcs = 0;
		ips_pm10_sum_pcs = 0;

		ips_pm01_max_pcs = 0;
		ips_pm01_min_pcs = 4000000000;
		ips_pm03_max_pcs = 0;
		ips_pm03_min_pcs = 4000000000;
		ips_pm05_max_pcs = 0;
		ips_pm05_min_pcs = 4000000000;
		ips_pm1_max_pcs = 0;
		ips_pm1_min_pcs = 4000000000;
		ips_pm25_max_pcs = 0;
		ips_pm25_min_pcs = 4000000000;
		ips_pm5_max_pcs = 0;
		ips_pm5_min_pcs = 4000000000;
		ips_pm10_max_pcs = 0;
		ips_pm10_min_pcs = 4000000000;

		if (cfg::sending_intervall_ms > (WARMUPTIME_IPS_MS + READINGTIME_IPS_MS))
		{
			if (is_IPS_running)
			{
				debug_outln_info(F("Change IPS to stop after measure..."));
				IPS_cmd(PmSensorCmd3::Stop);
				is_IPS_running = false;
			}
		}
	}

	debug_outln_verbose(FPSTR(DBG_TXT_END_READING), FPSTR(SENSORS_IPS));

}
/*****************************************************************
 * read PPD42NS sensor values                                    *
 *****************************************************************/
static __noinline void fetchSensorPPD(String &s)
{
	debug_outln_verbose(FPSTR(DBG_TXT_START_READING), FPSTR(SENSORS_PPD42NS));

	if (msSince(starttime) <= SAMPLETIME_MS)
	{

		// Read pins connected to ppd42ns
		boolean valP1 = digitalRead(PPD_PIN_PM1);
		boolean valP2 = digitalRead(PPD_PIN_PM2);

		if (valP1 == LOW && trigP1 == false)
		{
			trigP1 = true;
			trigOnP1 = act_micro;
		}

		if (valP1 == HIGH && trigP1 == true)
		{
			lowpulseoccupancyP1 += act_micro - trigOnP1;
			trigP1 = false;
		}

		if (valP2 == LOW && trigP2 == false)
		{
			trigP2 = true;
			trigOnP2 = act_micro;
		}

		if (valP2 == HIGH && trigP2 == true)
		{
			unsigned long durationP2 = act_micro - trigOnP2;
			lowpulseoccupancyP2 += durationP2;
			trigP2 = false;
		}
	}
	// Checking if it is time to sample
	if (send_now)
	{
		auto calcConcentration = [](const float ratio)
		{
			/* spec sheet curve*/
			return (1.1f * ratio * ratio * ratio - 3.8f * ratio * ratio + 520.0f * ratio + 0.62f);
		};

		last_value_PPD_P1 = -1;
		last_value_PPD_P2 = -1;
		float ratio = lowpulseoccupancyP1 / (SAMPLETIME_MS * 10.0f);
		float concentration = calcConcentration(ratio);

		// json for push to api / P1
		last_value_PPD_P1 = concentration;
		add_Value2Json(s, F("durP1"), F("LPO P10    : "), lowpulseoccupancyP1);
		add_Value2Json(s, F("ratioP1"), F("Ratio PM10%: "), ratio);
		add_Value2Json(s, F("P1"), F("PM10 Count : "), last_value_PPD_P1);

		ratio = lowpulseoccupancyP2 / (SAMPLETIME_MS * 10.0f);
		concentration = calcConcentration(ratio);

		// json for push to api / P2
		last_value_PPD_P2 = concentration;
		add_Value2Json(s, F("durP2"), F("LPO PM25   : "), lowpulseoccupancyP2);
		add_Value2Json(s, F("ratioP2"), F("Ratio PM25%: "), ratio);
		add_Value2Json(s, F("P2"), F("PM25 Count : "), last_value_PPD_P2);

		debug_outln_info(FPSTR(DBG_TXT_SEP));
	}

	debug_outln_verbose(FPSTR(DBG_TXT_END_READING), FPSTR(SENSORS_PPD42NS));
}

/*****************************************************************
   read SPS30 PM sensor values
 *****************************************************************/
static void fetchSensorSPS30(String &s)
{
	debug_outln_verbose(FPSTR(DBG_TXT_START_READING), FPSTR(SENSORS_SPS30));

	last_value_SPS30_P0 = value_SPS30_P0 / SPS30_measurement_count;
	last_value_SPS30_P2 = value_SPS30_P2 / SPS30_measurement_count;
	last_value_SPS30_P4 = value_SPS30_P4 / SPS30_measurement_count;
	last_value_SPS30_P1 = value_SPS30_P1 / SPS30_measurement_count;
	last_value_SPS30_N05 = value_SPS30_N05 / SPS30_measurement_count;
	last_value_SPS30_N1 = value_SPS30_N1 / SPS30_measurement_count;
	last_value_SPS30_N25 = value_SPS30_N25 / SPS30_measurement_count;
	last_value_SPS30_N4 = value_SPS30_N4 / SPS30_measurement_count;
	last_value_SPS30_N10 = value_SPS30_N10 / SPS30_measurement_count;
	last_value_SPS30_TS = value_SPS30_TS / SPS30_measurement_count;

	add_Value2Json(s, F("SPS30_P0"), F("PM1.0: "), last_value_SPS30_P0);
	add_Value2Json(s, F("SPS30_P2"), F("PM2.5: "), last_value_SPS30_P2);
	add_Value2Json(s, F("SPS30_P4"), F("PM4.0: "), last_value_SPS30_P4);
	add_Value2Json(s, F("SPS30_P1"), F("PM 10: "), last_value_SPS30_P1);
	add_Value2Json(s, F("SPS30_N05"), F("NC0.5: "), last_value_SPS30_N05);
	add_Value2Json(s, F("SPS30_N1"), F("NC1.0: "), last_value_SPS30_N1);
	add_Value2Json(s, F("SPS30_N25"), F("NC2.5: "), last_value_SPS30_N25);
	add_Value2Json(s, F("SPS30_N4"), F("NC4.0: "), last_value_SPS30_N4);
	add_Value2Json(s, F("SPS30_N10"), F("NC10:  "), last_value_SPS30_N10);
	add_Value2Json(s, F("SPS30_TS"), F("TPS:   "), last_value_SPS30_TS);

	debug_outln_info(F("SPS30 read counter: "), String(SPS30_read_counter));
	debug_outln_info(F("SPS30 read error counter: "), String(SPS30_read_error_counter));

	SPS30_measurement_count = 0;
	SPS30_read_counter = 0;
	SPS30_read_error_counter = 0;
	value_SPS30_P0 = value_SPS30_P1 = value_SPS30_P2 = value_SPS30_P4 = 0.0;
	value_SPS30_N05 = value_SPS30_N1 = value_SPS30_N25 = value_SPS30_N10 = value_SPS30_N4 = 0.0;
	value_SPS30_TS = 0.0;

	debug_outln_verbose(FPSTR(DBG_TXT_END_READING), FPSTR(SENSORS_SPS30));
	debug_outln_info(FPSTR(DBG_TXT_SEP));
}

/*****************************************************************
   read DNMS values
 *****************************************************************/
static void fetchSensorDNMS(String &s)
{
	static bool dnms_error = false;
	debug_outln_verbose(FPSTR(DBG_TXT_START_READING), FPSTR(SENSORS_DNMS));
	last_value_dnms_laeq = -1.0;
	last_value_dnms_la_min = -1.0;
	last_value_dnms_la_max = -1.0;

	if (dnms_calculate_leq() != 0)
	{
		dnms_error = true;
	}

	uint16_t data_ready = 0;
	dnms_error = true;

	for (unsigned i = 0; i < 20; i++)
	{
		delay(2);
		int16_t ret_dnms = dnms_read_data_ready(&data_ready);
		if ((ret_dnms == 0) && (data_ready != 0))
		{
			dnms_error = false;
			break;
		}
	}
	if (!dnms_error)
	{
		struct dnms_measurements dnms_values;
		if (dnms_read_leq(&dnms_values) == 0)
		{
			float dnms_corr_value = readCorrectionOffset(cfg::dnms_correction);
			last_value_dnms_laeq = dnms_values.leq_a + dnms_corr_value;
			last_value_dnms_la_min = dnms_values.leq_a_min + dnms_corr_value;
			last_value_dnms_la_max = dnms_values.leq_a_max + dnms_corr_value;
		}
		else
		{
			dnms_error = true;
		}
	}
	if (dnms_error)
	{
		dnms_reset(); // try to reset dnms
		debug_outln_error(F("DNMS read failed"));
	}
	else
	{
		add_Value2Json(s, F("DNMS_noise_LAeq"), F("LAeq: "), last_value_dnms_laeq);
		add_Value2Json(s, F("DNMS_noise_LA_min"), F("LA_MIN: "), last_value_dnms_la_min);
		add_Value2Json(s, F("DNMS_noise_LA_max"), F("LA_MAX: "), last_value_dnms_la_max);
	}
	debug_outln_verbose(FPSTR(DBG_TXT_END_READING), FPSTR(SENSORS_DNMS));
	debug_outln_info(FPSTR(DBG_TXT_SEP));
}

/*****************************************************************
 * read GPS sensor values                                        *
 *****************************************************************/
static __noinline void fetchSensorGPS(String &s)
{
	debug_outln_verbose(FPSTR(DBG_TXT_START_READING), "GPS");

	if (gps.location.isUpdated())
	{
		if (gps.location.isValid())
		{
			last_value_GPS_lat = gps.location.lat();
			last_value_GPS_lon = gps.location.lng();
		}
		else
		{
			last_value_GPS_lat = -200;
			last_value_GPS_lon = -200;
			debug_outln_verbose(F("Lat/Lng INVALID"));
		}
		if (gps.altitude.isValid())
		{
			last_value_GPS_alt = gps.altitude.meters();
		}
		else
		{
			last_value_GPS_alt = -1000;
			debug_outln_verbose(F("Altitude INVALID"));
		}
		if (!gps.date.isValid())
		{
			debug_outln_verbose(F("Date INVALID"));
		}
		if (!gps.time.isValid())
		{
			debug_outln_verbose(F("Time: INVALID"));
		}
		if (gps.date.isValid() && gps.time.isValid())
		{
			char gps_datetime[37];
			snprintf_P(gps_datetime, sizeof(gps_datetime), PSTR("%04d-%02d-%02dT%02d:%02d:%02d.%03d"),
					   gps.date.year(), gps.date.month(), gps.date.day(), gps.time.hour(), gps.time.minute(), gps.time.second(), gps.time.centisecond());
			last_value_GPS_timestamp = gps_datetime;
		}
		else
		{
			//define a default value
			last_value_GPS_timestamp = F("1970-01-01T00:00:00.000");
		}
	}

	if (send_now)
	{
		debug_outln_info(F("Lat: "), String(last_value_GPS_lat, 6));
		debug_outln_info(F("Lng: "), String(last_value_GPS_lon, 6));
		debug_outln_info(F("DateTime: "), last_value_GPS_timestamp);

		add_Value2Json(s, F("GPS_lat"), String(last_value_GPS_lat, 6));
		add_Value2Json(s, F("GPS_lon"), String(last_value_GPS_lon, 6));
		add_Value2Json(s, F("GPS_height"), F("Altitude: "), last_value_GPS_alt);
		add_Value2Json(s, F("GPS_timestamp"), last_value_GPS_timestamp);
		debug_outln_info(FPSTR(DBG_TXT_SEP));
	}

	if (count_sends > 0 && gps.charsProcessed() < 10)
	{
		debug_outln_error(F("No GPS data received: check wiring"));
		gps_init_failed = true;
	}

	debug_outln_verbose(FPSTR(DBG_TXT_END_READING), "GPS");
}




/*****************************************************************
 * OTAUpdate                                                     *
 *****************************************************************/

static bool fwDownloadStream(WiFiClientSecure &client, const String &url, Stream *ostream)
{

	HTTPClient http;
	int bytes_written = -1;

	// work with 128kbit/s downlinks
	http.setTimeout(60 * 1000);
	String agent(SOFTWARE_VERSION);
	agent += ' ';
	agent += esp_chipid;
	agent += "/";
	agent += esp_mac_id;
	agent += ' ';
	if (cfg::npm_read)
	{
		agent += NPM_version_date();
	}else if (cfg::ips_read)
	{
		agent += IPS_version_date();

	}
	else
	{
		agent += SDS_version_date();
	}
	agent += ' ';
	agent += String(cfg::current_lang);
	agent += ' ';
	agent += String(CURRENT_LANG);
	agent += ' ';
	if (cfg::use_beta)
	{
		agent += F("BETA");
	}

	http.setUserAgent(agent);
	http.setReuse(false);

	debug_outln_verbose(F("HTTP GET: "), String(FPSTR(FW_DOWNLOAD_HOST)) + ':' + String(FW_DOWNLOAD_PORT) + url);

	if (http.begin(client, FPSTR(FW_DOWNLOAD_HOST), FW_DOWNLOAD_PORT, url))
	{
		int r = http.GET();
		debug_outln_verbose(F("GET r: "), String(r));
		last_update_returncode = r;
		if (r == HTTP_CODE_OK)
		{
			bytes_written = http.writeToStream(ostream);
		}
		http.end();
	}

	debug_outln_verbose(F("bytes written: "), String(bytes_written));

	if (bytes_written > 0)
		return true;

	last_update_returncode = bytes_written ;
	Debug.println( http.errorToString(bytes_written) );
	return false;
}

static bool fwDownloadStreamFile(WiFiClientSecure &client, const String &url, const String &fname)
{

	String fname_new(fname);
	fname_new += F(".new");
	bool downloadSuccess = false;

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"
	File fwFile = SPIFFS.open(fname_new, "w");
	if (fwFile)
	{
		downloadSuccess = fwDownloadStream(client, url, &fwFile);
		fwFile.close();
		if (downloadSuccess)
		{
			SPIFFS.remove(fname);
			SPIFFS.rename(fname_new, fname);
			debug_outln_info(F("Success downloading: "), url);
		}
	}

	if (downloadSuccess)
		return true;

	SPIFFS.remove(fname_new);
#pragma GCC diagnostic pop
	return false;
}

static void twoStageOTAUpdate()
{

	if (!cfg::auto_update)
		return;

#if defined(ESP8266)
	debug_outln_info(F("twoStageOTAUpdate"));

	String lang_variant(cfg::current_lang);
	if (lang_variant.length() != 2)
	{
		lang_variant = CURRENT_LANG;
	}
	lang_variant.toLowerCase();

	String fetch_name(F(OTA_BASENAME "/update/latest_"));
	if (cfg::use_beta)
	{
		fetch_name = F(OTA_BASENAME "/beta/latest_");
	}
	fetch_name += lang_variant;
	fetch_name += F(".bin");

	WiFiClientSecure client;
	BearSSL::Session clientSession;

	client.setBufferSizes(1024, TCP_MSS > 1024 ? 2048 : 1024);
	client.setCiphersLessSecure();
	client.setSession(&clientSession);
	configureCACertTrustAnchor(&client);

	String fetch_md5_name(fetch_name);
	fetch_md5_name += F(".md5");

	StreamString newFwmd5;
	if (!fwDownloadStream(client, fetch_md5_name, &newFwmd5))
		return;

	newFwmd5.trim();
	if (newFwmd5 == ESP.getSketchMD5())
	{
		display_debug(FPSTR(DBG_TXT_UPDATE), FPSTR(DBG_TXT_UPDATE_NO_UPDATE));
		debug_outln_verbose(F("No newer version available."));
		return;
	}

	debug_outln_info(F("Update md5: "), newFwmd5);
	debug_outln_info(F("Sketch md5: "), ESP.getSketchMD5());

	// We're entering update phase, kill off everything else
	WiFiUDP::stopAll();
	WiFiClient::stopAllExcept(&client);
	delay(100);

	String firmware_name(F("/firmware.bin"));
	String firmware_md5(F("/firmware.bin.md5"));
	String loader_name(F("/loader.bin"));
	if (!fwDownloadStreamFile(client, fetch_name, firmware_name))
		return;
	if (!fwDownloadStreamFile(client, fetch_md5_name, firmware_md5))
		return;
	if (!fwDownloadStreamFile(client, FPSTR(FW_2ND_LOADER_URL), loader_name))
		return;

		// SPIFFS is deprecated, we know
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"
	File fwFile = SPIFFS.open(firmware_name, "r");
	if (!fwFile)
	{
		SPIFFS.remove(firmware_name);
		SPIFFS.remove(firmware_md5);
		debug_outln_error(F("Failed reopening fw file.."));
		return;
	}
	size_t fwSize = fwFile.size();
	MD5Builder md5;
	md5.begin();
	md5.addStream(fwFile, fwSize);
	md5.calculate();
	fwFile.close();
	String md5String = md5.toString();

	// Firmware is always at least 128 kB and padded to 16 bytes
	if (fwSize < (1 << 17) || (fwSize % 16 != 0) || newFwmd5 != md5String)
	{
		debug_outln_info(F("FW download failed validation.. deleting"));
		SPIFFS.remove(firmware_name);
		SPIFFS.remove(firmware_md5);
		return;
	}

	StreamString loaderMD5;
	if (!fwDownloadStream(client, String(FPSTR(FW_2ND_LOADER_URL)) + F(".md5"), &loaderMD5))
		return;

	loaderMD5.trim();

	debug_outln_info(F("launching 2nd stage"));
	if (!launchUpdateLoader(loaderMD5))
	{
		debug_outln_error(FPSTR(DBG_TXT_UPDATE_FAILED));
		display_debug(FPSTR(DBG_TXT_UPDATE), FPSTR(DBG_TXT_UPDATE_FAILED));
		SPIFFS.remove(firmware_name);
		SPIFFS.remove(firmware_md5);
		return;
	}
#pragma GCC diagnostic pop

	sensor_restart();
#endif
}

static String displayGenerateFooter(unsigned int screen_count)
{
	String display_footer;
	for (unsigned int i = 0; i < screen_count; ++i)
	{
		display_footer += (i != (next_display_count % screen_count)) ? " . " : " o ";
	}
	return display_footer;
}

/*****************************************************************
 * display values                                                *
 *****************************************************************/
static void display_values()
{
	float t_value = -128.0;
	float h_value = -1.0;
	float p_value = -1.0;
	String t_sensor, h_sensor, p_sensor, s_sensor;
	float pm25_value = -1.0;
	float pm01_value = -1.0;
	float pm04_value = -1.0;
	float pm10_value = -1.0;
	String pm01_sensor;
	String pm10_sensor;
	String pm25_sensor;
	String pm001_sensor;
	String pm003_sensor;
	String pm005_sensor;
	String pm05_sensor;
	float nc005_value = -1.0;
	float nc010_value = -1.0;
	float nc025_value = -1.0;
	float nc040_value = -1.0;
	float nc100_value = -1.0;
	float la_eq_value = -1.0;
	float la_max_value = -1.0;
	float la_min_value = -1.0;
	String la_sensor;
	float tps_value = -1.0;
	double lat_value = -200.0;
	double lon_value = -200.0;
	double alt_value = -1000.0;
	String display_header;
	String display_lines[3] = {"", "", ""};
	uint8_t screen_count = 0;
	uint8_t screens[8];
	int line_count = 0;
	debug_outln_info(F("output values to display..."));
	if (cfg::ppd_read)
	{
		pm10_value = last_value_PPD_P1;
		pm10_sensor = FPSTR(SENSORS_PPD42NS);
		pm25_value = last_value_PPD_P2;
		pm25_sensor = FPSTR(SENSORS_PPD42NS);
	}
	if (cfg::pms_read)
	{
		pm10_value = last_value_PMS_P1;
		pm10_sensor = FPSTR(SENSORS_PMSx003);
		pm25_value = last_value_PMS_P2;
		pm25_sensor = FPSTR(SENSORS_PMSx003);
	}
	if (cfg::hpm_read)
	{
		pm10_value = last_value_HPM_P1;
		pm10_sensor = FPSTR(SENSORS_HPM);
		pm25_value = last_value_HPM_P2;
		pm25_sensor = FPSTR(SENSORS_HPM);
	}
	if (cfg::npm_read)
	{
		pm01_value = last_value_NPM_P0;
		pm10_value = last_value_NPM_P1;
		pm25_value = last_value_NPM_P2;
		pm01_sensor = FPSTR(SENSORS_NPM);
		pm10_sensor = FPSTR(SENSORS_NPM);
		pm25_sensor = FPSTR(SENSORS_NPM);
		nc010_value = last_value_NPM_N1;
		nc100_value = last_value_NPM_N10;
		nc025_value = last_value_NPM_N25;
	}
	if (cfg::ips_read)
	{
		pm01_value = last_value_IPS_P0;
		pm10_value = last_value_IPS_P1;
		pm25_value = last_value_IPS_P2;
		pm001_sensor = FPSTR(SENSORS_IPS);
		pm003_sensor = FPSTR(SENSORS_IPS);
		pm005_sensor = FPSTR(SENSORS_IPS);
		pm01_sensor = FPSTR(SENSORS_IPS);
		pm10_sensor = FPSTR(SENSORS_IPS);
		pm25_sensor = FPSTR(SENSORS_IPS);
		pm05_sensor = FPSTR(SENSORS_IPS);
		nc010_value = last_value_IPS_N1;
		nc100_value = last_value_IPS_N10;
		nc025_value = last_value_IPS_N25;
		nc005_value = last_value_IPS_N05;
	}
	if (cfg::sps30_read)
	{
		pm10_sensor = FPSTR(SENSORS_SPS30);
		pm25_sensor = FPSTR(SENSORS_SPS30);
		pm01_value = last_value_SPS30_P0;
		pm25_value = last_value_SPS30_P2;
		pm04_value = last_value_SPS30_P4;
		pm10_value = last_value_SPS30_P1;
		nc005_value = last_value_SPS30_N05;
		nc010_value = last_value_SPS30_N1;
		nc025_value = last_value_SPS30_N25;
		nc040_value = last_value_SPS30_N4;
		nc100_value = last_value_SPS30_N10;
		tps_value = last_value_SPS30_TS;
	}
	if (cfg::sds_read)
	{
		pm10_sensor = pm25_sensor = FPSTR(SENSORS_SDS011);
		pm10_value = last_value_SDS_P1;
		pm25_value = last_value_SDS_P2;
	}
	if (cfg::dht_read)
	{
		t_sensor = h_sensor = FPSTR(SENSORS_DHT22);
		t_value = last_value_DHT_T;
		h_value = last_value_DHT_H;
	}
	if (cfg::soil_read)
	{
		s_sensor = FPSTR(SENSORS_SOIL);
	}
	if (cfg::ds18b20_read)
	{
		t_sensor = FPSTR(SENSORS_DS18B20);
		t_value = last_value_DS18B20_T;
	}
	if (cfg::htu21d_read)
	{
		h_sensor = t_sensor = FPSTR(SENSORS_HTU21D);
		t_value = last_value_HTU21D_T;
		h_value = last_value_HTU21D_H;
	}
	if (cfg::bmp_read)
	{
		t_sensor = h_sensor = FPSTR(SENSORS_BMP180);
		t_value = last_value_BMP_T;
		p_value = last_value_BMP_P;
	}
	if (cfg::bmx280_read)
	{
		t_sensor = p_sensor = FPSTR(SENSORS_BMP280);
		t_value = last_value_BMX280_T;
		p_value = last_value_BMX280_P;
		if (bmx280.sensorID() == BME280_SENSOR_ID)
		{
			h_sensor = t_sensor = FPSTR(SENSORS_BME280);
			h_value = last_value_BME280_H;
		}
	}
	if (cfg::sht3x_read)
	{
		h_sensor = t_sensor = FPSTR(SENSORS_SHT3X);
		t_value = last_value_SHT3X_T;
		h_value = last_value_SHT3X_H;
	}
	if (cfg::dnms_read)
	{
		la_sensor = FPSTR(SENSORS_DNMS);
		la_eq_value = last_value_dnms_laeq;
		la_max_value = last_value_dnms_la_max;
		la_min_value = last_value_dnms_la_min;
	}
	if (cfg::gps_read)
	{
		lat_value = last_value_GPS_lat;
		lon_value = last_value_GPS_lon;
		alt_value = last_value_GPS_alt;
	}
	if (cfg::ppd_read || cfg::pms_read || cfg::hpm_read || cfg::sds_read)
	{
		screens[screen_count++] = 1;
	}
	if (cfg::npm_read)
	{
		screens[screen_count++] = 9;
		screens[screen_count++] = 10; 
	}
	if (cfg::ips_read)
	{
		screens[screen_count++] = 11;  //A VOIR POUR AJOUTER DES ÈCRANS
	}
	if (cfg::sps30_read)
	{
		screens[screen_count++] = 2;
	}
	if (cfg::dht_read || cfg::ds18b20_read || cfg::htu21d_read || cfg::bmp_read || cfg::bmx280_read || cfg::sht3x_read)
	{
		screens[screen_count++] = 3;
	}
	if (cfg::soil_read)
	{
		screens[screen_count++] = 3;
	}
	if (cfg::scd30_read)
	{
		screens[screen_count++] = 4;
	}
	if (cfg::gps_read)
	{
		screens[screen_count++] = 5;
	}
	if (cfg::dnms_read)
	{
		screens[screen_count++] = 6;
	}
	if (cfg::display_wifi_info)
	{
		screens[screen_count++] = 7; // Wifi info
	}
	if (cfg::display_device_info)
	{
		screens[screen_count++] = 8; // chipID, firmware and count of measurements
	}
	// update size of "screens" when adding more screens!
	if (cfg::has_display || cfg::has_sh1106 || lcd_2004)
	{
		switch (screens[next_display_count % screen_count])
		{
		case 1:
			display_header = pm25_sensor;
			if (pm25_sensor != pm10_sensor)
			{
				display_header += " / " + pm10_sensor;
			}
			display_lines[0] = std::move(tmpl(F("PM2.5: {v} µg/m³"), check_display_value(pm25_value, -1, 1, 6)));
			display_lines[1] = std::move(tmpl(F("PM10: {v} µg/m³"), check_display_value(pm10_value, -1, 1, 6)));
			display_lines[2] = emptyString;
			break;
		case 2:
			display_header = FPSTR(SENSORS_SPS30);
			display_lines[0] = "PM: " + check_display_value(pm01_value, -1, 1, 4) + " " + check_display_value(pm25_value, -1, 1, 4) + " " + check_display_value(pm04_value, -1, 1, 4) + " " + check_display_value(pm10_value, -1, 1, 4);
			display_lines[1] = "NC: " + check_display_value(nc005_value, -1, 0, 3) + " " + check_display_value(nc010_value, -1, 0, 3) + " " + check_display_value(nc025_value, -1, 0, 3) + " " + check_display_value(nc040_value, -1, 0, 3) + " " + check_display_value(nc100_value, -1, 0, 3);
			display_lines[2] = std::move(tmpl(F("TPS: {v} µm"), check_display_value(tps_value, -1, 2, 5)));
			break;
		case 3:
			display_header = t_sensor;
			if (h_sensor && t_sensor != h_sensor)
			{
				display_header += " / " + h_sensor;
			}
			if ((h_sensor && p_sensor && (h_sensor != p_sensor)) || (h_sensor == "" && p_sensor && (t_sensor != p_sensor)))
			{
				display_header += " / " + p_sensor;
			}
			if (t_sensor != "")
			{
				display_lines[line_count] = "Temp.: ";
				display_lines[line_count] += check_display_value(t_value, -128, 1, 6);
				display_lines[line_count++] += " °C";
			}
			if (h_sensor != "")
			{
				display_lines[line_count] = "Hum.:  ";
				display_lines[line_count] += check_display_value(h_value, -1, 1, 6);
				display_lines[line_count++] += " %";
			}
			if (p_sensor != "")
			{
				display_lines[line_count] = "Pres.: ";
				display_lines[line_count] += check_display_value(p_value / 100, (-1 / 100.0), 1, 6);
				display_lines[line_count++] += " hPa";
			}
			while (line_count < 3)
			{
				display_lines[line_count++] = emptyString;
			}
			break;
		case 4:
			display_header = "SCD30";
			display_lines[0] = "Temp.: ";
			display_lines[0] += check_display_value(last_value_SCD30_T, -128, 1, 5);
			display_lines[0] += " °C";
			display_lines[1] = "Hum.:  ";
			display_lines[1] += check_display_value(last_value_SCD30_H, -1, 1, 5);
			display_lines[1] += " %";
			display_lines[2] = "CO2:   ";
			display_lines[2] += check_display_value(last_value_SCD30_CO2, 0, 0, 5);
			display_lines[2] += " ppm";
			break;
		case 5:
			display_header = "NEO6M";
			display_lines[0] = "Lat: ";
			display_lines[0] += check_display_value(lat_value, -200.0, 6, 10);
			display_lines[1] = "Lon: ";
			display_lines[1] += check_display_value(lon_value, -200.0, 6, 10);
			display_lines[2] = "Alt: ";
			display_lines[2] += check_display_value(alt_value, -1000.0, 2, 10);
			break;
		case 6:
			display_header = FPSTR(SENSORS_DNMS);
			display_lines[0] = std::move(tmpl(F("LAeq: {v} db(A)"), check_display_value(la_eq_value, -1, 1, 6)));
			display_lines[1] = std::move(tmpl(F("LA_max: {v} db(A)"), check_display_value(la_max_value, -1, 1, 6)));
			display_lines[2] = std::move(tmpl(F("LA_min: {v} db(A)"), check_display_value(la_min_value, -1, 1, 6)));
			break;
		case 7:
			display_header = F("Wifi info");
			display_lines[0] = "IP: ";
			display_lines[0] += WiFi.localIP().toString();
			display_lines[1] = "SSID: ";
			display_lines[1] += WiFi.SSID();
			display_lines[2] = std::move(tmpl(F("Signal: {v} %"), String(calcWiFiSignalQuality(last_signal_strength))));
			break;
		case 8:
			display_header = F("Device Info");
			display_lines[0] = "ID: ";
			display_lines[0] += esp_chipid;
			display_lines[1] = "FW: ";
			display_lines[1] += SOFTWARE_VERSION;
			display_lines[2] = F("Measurements: ");
			display_lines[2] += String(count_sends);
			break;
		case 9:
		    display_header = F("Tera Next PM");
			display_lines[0] = std::move(tmpl(F("PM1: {v} µg/m³"), check_display_value(pm01_value, -1, 1, 6)));
			display_lines[1] = std::move(tmpl(F("PM2.5: {v} µg/m³"), check_display_value(pm25_value, -1, 1, 6)));
			display_lines[2] = std::move(tmpl(F("PM10: {v} µg/m³"), check_display_value(pm10_value, -1, 1, 6)));
			break;
		case 10:
		    display_header = F("Tera Next PM");
			display_lines[0] = current_state_npm;
			display_lines[1] = F("T_NPM / RH_NPM");
			display_lines[2] = current_th_npm;
			break;
		case 11:
		    display_header = F("Piera IPS-7100");
			display_lines[0] = std::move(tmpl(F("PM1: {v} µg/m³"), check_display_value(pm01_value, -1, 1, 6)));
			display_lines[1] = std::move(tmpl(F("PM2.5: {v} µg/m³"), check_display_value(pm25_value, -1, 1, 6)));
			display_lines[2] = std::move(tmpl(F("PM10: {v} µg/m³"), check_display_value(pm10_value, -1, 1, 6)));
			break;
		}

		if (oled_ssd1306)
		{
			oled_ssd1306->clear();
			oled_ssd1306->displayOn();
			oled_ssd1306->setTextAlignment(TEXT_ALIGN_CENTER);
			oled_ssd1306->drawString(64, 1, display_header);
			oled_ssd1306->setTextAlignment(TEXT_ALIGN_LEFT);
			oled_ssd1306->drawString(0, 16, display_lines[0]);
			oled_ssd1306->drawString(0, 28, display_lines[1]);
			oled_ssd1306->drawString(0, 40, display_lines[2]);
			oled_ssd1306->setTextAlignment(TEXT_ALIGN_CENTER);
			oled_ssd1306->drawString(64, 52, displayGenerateFooter(screen_count));
			oled_ssd1306->display();
		}
		if (oled_sh1106)
		{
			oled_sh1106->clear();
			oled_sh1106->displayOn();
			oled_sh1106->setTextAlignment(TEXT_ALIGN_CENTER);
			oled_sh1106->drawString(64, 1, display_header);
			oled_sh1106->setTextAlignment(TEXT_ALIGN_LEFT);
			oled_sh1106->drawString(0, 16, display_lines[0]);
			oled_sh1106->drawString(0, 28, display_lines[1]);
			oled_sh1106->drawString(0, 40, display_lines[2]);
			oled_sh1106->setTextAlignment(TEXT_ALIGN_CENTER);
			oled_sh1106->drawString(64, 52, displayGenerateFooter(screen_count));
			oled_sh1106->display();
		}
		if (lcd_2004)
		{
			display_header = std::move(String((next_display_count % screen_count) + 1) + '/' + String(screen_count) + ' ' + display_header);
			display_lines[0].replace(" µg/m³", emptyString);
			display_lines[0].replace("°", String(char(223)));
			display_lines[1].replace(" µg/m³", emptyString);
			display_lines[2].replace(" µg/m³", emptyString);
			lcd_2004->clear();
			lcd_2004->setCursor(0, 0);
			lcd_2004->print(display_header);
			lcd_2004->setCursor(0, 1);
			lcd_2004->print(display_lines[0]);
			lcd_2004->setCursor(0, 2);
			lcd_2004->print(display_lines[1]);
			lcd_2004->setCursor(0, 3);
			lcd_2004->print(display_lines[2]);
		}
	}

	// ----5----0----5----0
	// PM10/2.5: 1999/999
	// T/H: -10.0°C/100.0%
	// T/P: -10.0°C/1000hPa

	if (lcd_1602)
	{
		switch (screens[next_display_count % screen_count])
		{
		case 1:
			display_lines[0] = "PM2.5: ";
			display_lines[0] += check_display_value(pm25_value, -1, 1, 6);
			display_lines[1] = "PM10:  ";
			display_lines[1] += check_display_value(pm10_value, -1, 1, 6);
			break;
		case 2:
			display_lines[0] = "PM1.0: ";
			display_lines[0] += check_display_value(pm01_value, -1, 1, 4);
			display_lines[1] = "PM4: ";
			display_lines[1] += check_display_value(pm04_value, -1, 1, 4);
			break;
		case 3:
			display_lines[0] = std::move(tmpl(F("T: {v} °C"), check_display_value(t_value, -128, 1, 6)));
			display_lines[1] = std::move(tmpl(F("H: {v} %"), check_display_value(h_value, -1, 1, 6)));
			break;
		case 4:
			display_lines[0] = std::move(tmpl(F("T/H: {v}"), check_display_value(last_value_SCD30_T, -128, 1, 5) + " / " + check_display_value(last_value_SCD30_H, -1, 0, 3)));
			display_lines[1] = std::move(tmpl(F("CO2: {v} ppm"), check_display_value(last_value_SCD30_CO2, 0, 0, 6)));
			break;
		case 5:
			display_lines[0] = "Lat: ";
			display_lines[0] += check_display_value(lat_value, -200.0, 6, 11);
			display_lines[1] = "Lon: ";
			display_lines[1] += check_display_value(lon_value, -200.0, 6, 11);
			break;
		case 6:
			display_lines[0] = std::move(tmpl(F("LAeq: {v} db(A)"), check_display_value(la_eq_value, -1, 1, 6)));
			display_lines[1] = std::move(tmpl(F("LA_max: {v} db(A)"), check_display_value(la_max_value, -1, 1, 6)));
			break;
		case 7:
			display_lines[0] = WiFi.localIP().toString();
			display_lines[1] = WiFi.SSID();
			break;
		case 8:
			display_lines[0] = "ID: ";
			display_lines[0] += esp_chipid;
			display_lines[1] = "FW: ";
			display_lines[1] += SOFTWARE_VERSION;
			break;
		case 9:
			display_lines[0] = "PM1: ";
			display_lines[0] += check_display_value(pm01_value, -1, 1, 6);
			display_lines[1] = "PM2.5: ";
			display_lines[1] += check_display_value(pm25_value, -1, 1, 6);
			break;
		case 10:
			display_lines[0] = current_state_npm;
			display_lines[1] = current_th_npm;
			break;
		case 11:
			display_lines[0] = "PM1: ";
			display_lines[0] += check_display_value(pm01_value, -1, 1, 6);
			display_lines[1] = "PM2.5: ";
			display_lines[1] += check_display_value(pm25_value, -1, 1, 6);
			break;
		}

		display_lines[0].replace("°", String(char(223)));

		lcd_1602->clear();
		lcd_1602->setCursor(0, 0);
		lcd_1602->print(display_lines[0]);
		lcd_1602->setCursor(0, 1);
		lcd_1602->print(display_lines[1]);
	}
	yield();
	next_display_count++;
}

/*****************************************************************
 * Init LCD/OLED display                                         *
 *****************************************************************/
static void init_display()
{
	if (cfg::has_display)
	{
		oled_ssd1306 = new SSD1306(0x3c, I2C_PIN_SDA, I2C_PIN_SCL);
		oled_ssd1306->init();
		if (cfg::has_flipped_display)
		{
			oled_ssd1306->flipScreenVertically();
		}
	}
	if (cfg::has_sh1106)
	{
		oled_sh1106 = new SH1106(0x3c, I2C_PIN_SDA, I2C_PIN_SCL);
		oled_sh1106->init();
		if (cfg::has_flipped_display)
		{
			oled_sh1106->flipScreenVertically();
		}
	}
	if (cfg::has_lcd1602) {
		lcd_1602 = new LiquidCrystal_I2C(
			lcd_1602_default_i2c_address, 
			lcd_1602_columns, 
			lcd_1602_rows);
	} else if (cfg::has_lcd1602_27) {
		lcd_1602 = new LiquidCrystal_I2C(
			lcd_1602_alternate_i2c_address, 
			lcd_1602_columns, 
			lcd_1602_rows);
	}
	if (lcd_1602)
	{
		lcd_1602->init();
		lcd_1602->backlight();
	}
	if (cfg::has_lcd2004) {
		lcd_2004 = new LiquidCrystal_I2C(
			lcd_2004_default_i2c_address, 
			lcd_2004_columns, 
			lcd_2004_rows);
	} else if (cfg::has_lcd2004_27) {
		lcd_2004 = new LiquidCrystal_I2C(
			lcd_2004_alternate_i2c_address, 
			lcd_2004_columns, 
			lcd_2004_rows);
	}
	if (lcd_2004)
	{
		lcd_2004->init();
		lcd_2004->backlight();
	}

	// reset back to 100k as the OLEDDisplay initialization is
	// modifying the I2C speed to 400k, which overwhelms some of the
	// sensors.
	Wire.setClock(100000);
	Wire.setClockStretchLimit(150000);
}

/*****************************************************************
 * Init BMP280/BME280                                            *
 *****************************************************************/
/*****************************************************************
 * I2C-Bus freigeben                                             *
 *****************************************************************/
// Befund von i2c_bus_entsperren(), als Bitmaske.
static constexpr uint8_t I2C_SDA_WAR_LOW = 0x01;
static constexpr uint8_t I2C_SCL_WAR_LOW = 0x02;
static constexpr uint8_t I2C_BLEIBT_BLOCKIERT = 0x80;

// Eine I2C-Leitung so bedienen wie der Wire-Treiber des ESP8266-Kerns:
// High heisst loslassen (Eingang mit Pull-up), Low heisst Ausgang einschalten.
// Das Ausgangsregister des Pins muss dabei Low enthalten - siehe unten.
static void i2c_leitung(const uint8_t pin, const bool high)
{
	pinMode(pin, high ? INPUT_PULLUP : OUTPUT_OPEN_DRAIN);
	delayMicroseconds(5);
}

/*****************************************************************
 * Haelt ein Slave SDA fest, weil er eine Uebertragung nicht      *
 * abschliessen konnte, blockiert er den ganzen Bus. Der Wire-    *
 * Treiber des ESP8266 taktet dann nicht von selbst: er bricht    *
 * jede Uebertragung mit "Bus belegt" ab.                         *
 *                                                               *
 * Verfahren wie in der I2C-Spezifikation (UM10204, 3.1.16) und   *
 * in Linux (i2c_generic_scl_recovery): bis zu zehn Takte, jeder  *
 * mit anschliessendem STOP-Versuch. Laesst der Slave SDA los,    *
 * steigt SDA bei hohem SCL - das ist die STOP-Bedingung, und er  *
 * kehrt in den Ruhezustand zurueck. Haelt er SDA noch, bekommt   *
 * er den naechsten Takt. Dauert unter einer Millisekunde.        *
 *                                                               *
 * Die Fassung vom 11.10.2026 hatte zwei Fehler, die den Sensor   *
 * bis zum naechsten Abschalten der Versorgung lahmlegten:        *
 *                                                               *
 * 1. Sie endete mit digitalWrite(SDA/SCL, HIGH). Damit stand das *
 *    Ausgangsregister beider Pins auf High. Der Wire-Treiber     *
 *    zieht eine Leitung aber auf Low, indem er nur den Ausgang   *
 *    einschaltet (GPES), und verlaesst sich darauf, dass das      *
 *    Register Low enthaelt; pinMode() und Wire.begin() setzen es *
 *    nicht zurueck. Danach konnte der ESP8266 keinen einzigen    *
 *    Takt mehr erzeugen - jede Messung lieferte -141,86 Grad,    *
 *    jede weitere Entsperrung endete genauso.                    *
 * 2. Die STOP-Bedingung wurde ohne vorheriges SCL-Low erzeugt.   *
 *    Ein Slave, der gerade ein Byte quittiert, haelt SDA dann     *
 *    weiter fest, und neun Takte bringen ihn genau wieder in     *
 *    diese Quittung.                                             *
 *                                                               *
 * Rueckgabe: Befund als Bitmaske, 0 = Bus war und ist frei.      *
 *****************************************************************/
static uint8_t i2c_bus_entsperren()
{
	uint8_t befund = 0;
	pinMode(I2C_PIN_SDA, INPUT_PULLUP);
	pinMode(I2C_PIN_SCL, INPUT_PULLUP);
	// Ausgangsregister auf Low. Die Pins sind Eingaenge, auf dem Bus aendert
	// sich dadurch nichts.
	digitalWrite(I2C_PIN_SDA, LOW);
	digitalWrite(I2C_PIN_SCL, LOW);
	delayMicroseconds(10);
	if (digitalRead(I2C_PIN_SDA) == LOW)
	{
		befund |= I2C_SDA_WAR_LOW;
	}
	if (digitalRead(I2C_PIN_SCL) == LOW)
	{
		befund |= I2C_SCL_WAR_LOW;
	}

	for (uint8_t takt = 0; takt < 10; takt++)
	{
		i2c_leitung(I2C_PIN_SCL, false);
		i2c_leitung(I2C_PIN_SDA, false);
		i2c_leitung(I2C_PIN_SCL, true);
		i2c_leitung(I2C_PIN_SDA, true); // STOP, sofern der Slave SDA loslaesst
		if (digitalRead(I2C_PIN_SDA) == HIGH && digitalRead(I2C_PIN_SCL) == HIGH)
		{
			break;
		}
	}
	if (digitalRead(I2C_PIN_SDA) == LOW || digitalRead(I2C_PIN_SCL) == LOW)
	{
		befund |= I2C_BLEIBT_BLOCKIERT;
	}

	Wire.begin(I2C_PIN_SDA, I2C_PIN_SCL);
	Wire.setClock(100000);
	Wire.setClockStretchLimit(150000);
	return befund;
}

// Klartext zum Fehlercode des BMx280-Treibers (siehe BMX280::i2cFehler()).
static String i2c_fehlertext(const uint8_t code)
{
	switch (code)
	{
	case 0:
		return F("kein Übertragungsfehler");
	case 2:
		return F("Sensor quittiert seine Adresse nicht");
	case 3:
		return F("Sensor quittiert Daten nicht");
	case 4:
		return F("Bus belegt, SDA bei Übertragungsbeginn Low");
	case 5:
		return F("zu wenige Bytes empfangen");
	default:
		return String(F("Übertragungsfehler ")) + String(code);
	}
}

/*****************************************************************
 * BMx280 zurueckholen: Bus freigeben, dann vollstaendig neu      *
 * initialisieren (Kennung, Soft-Reset, Kalibrierdaten, Mess-     *
 * modus). Ein blosses setSampling() wie bisher genuegt nicht:    *
 * Bei gestoertem Bus scheitert jeder Schreibzugriff, und eine    *
 * beim Start falsch gelesene Kennung bliebe bis zum Neustart.    *
 * Der Befund steht im Protokoll und auf der Statusseite.         *
 *****************************************************************/
static bool bmx280_wiederherstellen(const __FlashStringHelper *anlass)
{
	const uint8_t fehler = bmx280.i2cFehler();
	const uint8_t bus = i2c_bus_entsperren();
	bool ok = false;
	if (bmx280_adresse != 0)
	{
		ok = initBMX280(bmx280_adresse);
	}
	if (!ok)
	{
		ok = initBMX280(bmx280_default_i2c_address) || initBMX280(bmx280_alternate_i2c_address);
	}
	bmx280_init_failed = !ok;
	++bmx280_rueckholungen;

	String befund(anlass);
	befund += F(": ");
	befund += i2c_fehlertext(fehler);
	if (bus & I2C_SDA_WAR_LOW)
	{
		befund += F(", SDA war Low");
	}
	if (bus & I2C_SCL_WAR_LOW)
	{
		befund += F(", SCL war Low");
	}
	if (bus & I2C_BLEIBT_BLOCKIERT)
	{
		befund += F(", Bus bleibt blockiert");
	}
	befund += ok ? F(" - Sensor wieder bereit") : F(" - Sensor antwortet nicht");
	debug_log_status(F("Messung"), String(F("BMP/BME280")), befund);
	bmx280_letzter_befund = timeStampString() + F(" ") + befund;
	return ok;
}

// Sucht einen nicht gefundenen BMx280 im Betrieb erneut, hoechstens einmal je
// Minute. Bisher blieb ein Fehlschlag beim Start bis zum naechsten Neustart
// bestehen, auch wenn der Sensor laengst wieder antwortete.
static void bmx280_erneut_suchen()
{
	static unsigned long letzte_suche = 0;
	static bool schon_gesucht = false;
	if (schon_gesucht && (millis() - letzte_suche) < 60000UL)
	{
		return;
	}
	schon_gesucht = true;
	letzte_suche = millis();
	bmx280_wiederherstellen(F("Erneute Suche"));
}


static bool initBMX280(char addr)
{
	debug_out(String(F("Trying BMx280 sensor on ")) + String(addr, HEX), DEBUG_MIN_INFO);

	if (bmx280.begin(addr))
	{
		bmx280_adresse = addr;
		debug_outln_info(FPSTR(DBG_TXT_FOUND));
		bmx280.setSampling(
			BMX280::MODE_FORCED,
			BMX280::SAMPLING_X1,
			BMX280::SAMPLING_X1,
			BMX280::SAMPLING_X1);
		return true;
	}
	else
	{
		debug_outln_info(FPSTR(DBG_TXT_NOT_FOUND));
		return false;
	}
}

/*****************************************************************
   Init SPS30 PM Sensor
 *****************************************************************/
static void initSPS30()
{
	char serial[SPS_MAX_SERIAL_LEN];
	debug_out(F("Trying SPS30 sensor on 0x69H "), DEBUG_MIN_INFO);
	sps30_reset();
	delay(200);
	if (sps30_get_serial(serial) != 0)
	{
		debug_outln_info(FPSTR(DBG_TXT_NOT_FOUND));

		debug_outln_info(F("Check SPS30 wiring"));
		sps30_init_failed = true;
		return;
	}
	debug_outln_info(F(" ... found, Serial-No.: "), String(serial));
	if (sps30_set_fan_auto_cleaning_interval(SPS30_AUTO_CLEANING_INTERVAL) != 0)
	{
		debug_outln_error(F("setting of Auto Cleaning Intervall SPS30 failed!"));
		sps30_init_failed = true;
		return;
	}
	delay(100);
	if (sps30_start_measurement() != 0)
	{
		debug_outln_error(F("SPS30 error starting measurement"));
		sps30_init_failed = true;
		return;
	}
}

/*****************************************************************
   Init DNMS - Digital Noise Measurement Sensor
 *****************************************************************/
static void initDNMS()
{
	char dnms_version[DNMS_MAX_VERSION_LEN + 1];

	debug_out(F("Trying DNMS sensor on 0x55H "), DEBUG_MIN_INFO);
	dnms_reset();
	delay(1000);
	if (dnms_read_version(dnms_version) != 0)
	{
		debug_outln_info(FPSTR(DBG_TXT_NOT_FOUND));
		debug_outln_error(F("Check DNMS wiring"));
		dnms_init_failed = true;
	}
	else
	{
		dnms_version[DNMS_MAX_VERSION_LEN] = 0;
		debug_outln_info(FPSTR(DBG_TXT_FOUND), String(": ") + String(dnms_version));
	}
}

/*****************************************************************
   Functions
 *****************************************************************/

static void powerOnTestSensors()
{
	if (cfg::ppd_read)
	{
		pinMode(PPD_PIN_PM1, INPUT_PULLUP); // Listen at the designated PIN
		pinMode(PPD_PIN_PM2, INPUT_PULLUP); // Listen at the designated PIN
		debug_outln_info(F("Read PPD..."));
	}

	if (cfg::sds_read)
	{
		debug_outln_info(F("Read SDS...: "), SDS_version_date());
		SDS_cmd(PmSensorCmd::ContinuousMode);
		delay(100);
		debug_outln_info(F("Stopping SDS011..."));
		is_SDS_running = SDS_cmd(PmSensorCmd::Stop);
	}

	if (cfg::pms_read)
	{
		debug_outln_info(F("Read PMS(1,3,5,6,7)003..."));
		PMS_cmd(PmSensorCmd::Start);
		delay(100);
		PMS_cmd(PmSensorCmd::ContinuousMode);
		delay(100);
		debug_outln_info(F("Stopping PMS..."));
		is_PMS_running = PMS_cmd(PmSensorCmd::Stop);
	}

	if (cfg::hpm_read)
	{
		debug_outln_info(F("Read HPM..."));
		HPM_cmd(PmSensorCmd::Start);
		delay(100);
		HPM_cmd(PmSensorCmd::ContinuousMode);
		delay(100);
		debug_outln_info(F("Stopping HPM..."));
		is_HPM_running = HPM_cmd(PmSensorCmd::Stop);
	}

	if (cfg::npm_read)
	{
		uint8_t test_state;
		delay(15000); //wait a bit to be sure Next PM is ready to receive instructions.
		test_state = NPM_get_state();
		if (test_state == 0x00)
		{
			debug_outln_info(F("NPM already started..."));
			is_NPM_running = true;
		}
		else if (test_state == 0x01)
		{
			debug_outln_info(F("Force start NPM...")); // to read the firmware version
			is_NPM_running = NPM_start_stop();
		}
		else
		{
			if (bitRead(test_state, 1) == 1)
			{
				debug_outln_info(F("Degraded state"));
			}
			else
			{
				debug_outln_info(F("Default state"));
			}
			if (bitRead(test_state, 2) == 1)
			{
				debug_outln_info(F("Not ready"));
			}
			if (bitRead(test_state, 3) == 1)
			{
				debug_outln_info(F("Heat error"));
			}
			if (bitRead(test_state, 4) == 1)
			{
				debug_outln_info(F("T/RH error"));
			}
			if (bitRead(test_state, 5) == 1)
			{
				debug_outln_info(F("Fan error"));

				// if (bitRead(test_state, 0) == 1){
				// 	debug_outln_info(F("Force start NPM..."));
				// 	is_NPM_running = NPM_start_stop();
				// 	delay(5000);
				// }
				// NPM_fan_speed();
				// delay(5000);
			}
			if (bitRead(test_state, 6) == 1)
			{
				debug_outln_info(F("Memory error"));
			}
			if (bitRead(test_state, 7) == 1)
			{
				debug_outln_info(F("Laser error"));
			}

			if (bitRead(test_state, 0) == 0)
			{
				debug_outln_info(F("NPM already started..."));
			}
			else
			{
				debug_outln_info(F("Force start NPM..."));
				is_NPM_running = NPM_start_stop();
			}
		}

		delay(15000); //prevent any buffer overload on ESP82666
		NPM_version_date();
		delay(3000); //prevent any buffer overload on ESP82666
		NPM_temp_humi();
		delay(2000); 

		if(!cfg::npm_fulltime) {
			is_NPM_running = NPM_start_stop();
			delay(2000); //prevent any buffer overload on ESP82666
		}else{
			is_NPM_running = true;
		}
	}

	if (cfg::ips_read)
	{
		IPS_cmd(PmSensorCmd3::Factory); //set to Factory
		delay(1000);
		IPS_version_date();
		delay(1000);
		IPS_cmd(PmSensorCmd3::Smoke); // no smoke detection
		delay(1000);
		IPS_cmd(PmSensorCmd3::Interval); //Set interval to 0 = manual mode
		delay(1000);
		IPS_cmd(PmSensorCmd3::Stop); 
		delay(1000);
		is_IPS_running = false;
	}

	if (cfg::sps30_read)
	{
		debug_outln_info(F("Read SPS30..."));
		initSPS30();
	}

	if (cfg::dht_read)
	{
		dht.begin(); // Start DHT
		debug_outln_info(F("Read DHT..."));
	}

	if (cfg::soil_read)
	{
		//soil.begin(); // Start Soil
		debug_outln_info(F("Read SOIL..."));
	}

	if (cfg::htu21d_read)
	{
		debug_outln_info(F("Read HTU21D..."));
		// begin() might return false when using Si7021
		// so validate reading via Humidity (will return 0.0 when failed)
		if (!htu21d.begin() && htu21d.readHumidity() < 1.0f)
		{
			debug_outln_error(F("Check HTU21D wiring"));
			htu21d_init_failed = true;
		}
	}

	if (cfg::bmp_read)
	{
		debug_outln_info(F("Read BMP..."));
		if (!bmp.begin())
		{
			debug_outln_error(F("No valid BMP085 sensor, check wiring!"));
			bmp_init_failed = true;
		}
	}

	if (cfg::bmx280_read)
	{
		debug_outln_info(F("Read BMx280..."));
		// Ein einzelner Versuch je Adresse schlaegt beim Systemstart sporadisch
		// fehl, obwohl der Sensor kurz darauf sauber antwortet. Da ein
		// Fehlschlag hier bis zum naechsten Neustart latcht, mehrfach versuchen.
		bool bmx280_gefunden = false;
		// Den Bus vor der Suche freigeben: Ein Software-Neustart schaltet den
		// Sensor nicht ab, ein angefangenes Byte haelt er also ueber den Neustart
		// hinweg fest.
		const uint8_t bus = i2c_bus_entsperren();
		if (bus != 0)
		{
			debug_log_status(F("Start"), String(F("I2C-Bus")),
				String(F("war blockiert, freigegeben (Befund ")) + String(bus, HEX) + F(")"));
		}
		for (uint8_t versuch = 0; versuch < 10 && !bmx280_gefunden; versuch++)
		{
			if (versuch)
			{
				delay(100);
				i2c_bus_entsperren();
			}
			bmx280_gefunden = initBMX280(bmx280_default_i2c_address) || initBMX280(bmx280_alternate_i2c_address);
		}
		if (!bmx280_gefunden) {
			debug_outln_error(F("Check BMx280 wiring"));
			bmx280_init_failed = true;
		}
	}

	if (cfg::sht3x_read)
	{
		debug_outln_info(F("Read SHT3x..."));
		if (!sht3x.begin())
		{
			debug_outln_error(F("Check SHT3x wiring"));
			sht3x_init_failed = true;
		}
	}

	if (cfg::scd30_read)
	{
		debug_outln_info(F("Read SCD30..."));
		if (!scd30.begin())
		{
			debug_outln_error(F("Check SCD30 wiring"));
			scd30_init_failed = true;
		}
/*		else
		{
			scd30.setMeasurementInterval(30);
		} */
	}

	if (cfg::ds18b20_read)
	{
		oneWire.begin(ONEWIRE_PIN);
		ds18b20.begin(); // Start DS18B20
		debug_outln_info(F("Read DS18B20..."));
	}

	if (cfg::dnms_read)
	{
		debug_outln_info(F("Read DNMS..."));
		initDNMS();
	}
}

static void logEnabledAPIs()
{
	debug_outln_info(F("Send to :"));
	if (cfg::send2dusti)
	{
		debug_outln_info(F("sensor.community"));
	}

	if (cfg::send2fsapp)
	{
		debug_outln_info(F("Feinstaub-App"));
	}

	if (cfg::send2madavi)
	{
		debug_outln_info(F("Madavi.de"));
	}

	if (cfg::send2csv)
	{
		debug_outln_info(F("Serial as CSV"));
	}

	if (cfg::send2custom)
	{
		debug_outln_info(F("custom API"));
	}

	if (cfg::send2aircms)
	{
		debug_outln_info(F("aircms API"));
	}

	if (cfg::send2influx)
	{
		debug_outln_info(F("custom influx DB"));
	}
	debug_outln_info(FPSTR(DBG_TXT_SEP));
	if (cfg::auto_update)
	{
		debug_outln_info(F("Auto-Update active..."));
	}
}

static void logEnabledDisplays()
{
	if (cfg::has_display || cfg::has_sh1106)
	{
		debug_outln_info(F("Show on OLED..."));
	}
	if (lcd_1602)
	{
		debug_outln_info(F("Show on LCD 1602 ..."));
	}
	if (lcd_2004)
	{
		debug_outln_info(F("Show on LCD 2004 ..."));
	}
}

static void setupNetworkTime()
{
	// server name ptrs must be persisted after the call to configTime because internally
	// the pointers are stored see implementation of lwip sntp_setservername()
	static char ntpServer1[18], ntpServer2[18];
#if defined(ESP8266)
	settimeofday_cb([]()
					{
						if (!sntp_time_set)
						{
							time_t now = time(nullptr);
							debug_outln_info(F("SNTP synced: "), ctime(&now));
							twoStageOTAUpdate();
							last_update_attempt = millis();
						}
						sntp_time_set++;
					});
#endif
	strcpy_P(ntpServer1, NTP_SERVER_1);
	strcpy_P(ntpServer2, NTP_SERVER_2);
	configTime(0, 0, ntpServer1, ntpServer2);
}

// Bildet die Datensaetze der uebrigen Ziele und reiht sie ein, siehe sende_einreihen().
// Gebildet wird hier, solange die Werte der endenden Periode noch stehen; nur die
// Uebertragung folgt spaeter.
static void sendDataToOptionalApis(const String &data)
{
	if (cfg::send2madavi)
	{
		sende_einreihen(LoggerMadavi, F("madavi.de"), data, 0, HOST_MADAVI, URL_MADAVI);
	}

	if (cfg::send2sensemap && (cfg::senseboxid[0] != '\0'))
	{
		String sensemap_data = "[";
		bool first = true;

		auto addVal = [&](const char* sid, const String& val) {
			if (sid[0] == '\0') return;
			if (!first) sensemap_data += ",";
			sensemap_data += "{\"sensor\":\"";
			sensemap_data += sid;
			sensemap_data += "\",\"value\":\"";
			sensemap_data += val;
			sensemap_data += "\"}";
			first = false;
		};

		// Fehlerwerte nicht als Messwerte veroeffentlichen. Die Sensorroutinen legen bei
		// einem Fehlschlag -128 (Temperaturen) oder -1 (alles uebrige) ab. Ohne diese
		// Pruefung erscheint ein ausgefallener Sensor auf der Karte mit -128 Grad statt
		// als Luecke - und eine Luecke ist die ehrlichere Angabe. Der Hauptdatensatz
		// fuer sensor.community und InfluxDB hat dieses Problem nicht, dort werden die
		// Werte nur im Erfolgsfall eingetragen.
		auto addMeasured = [&](const char* sid, const float value, const float sentinel) {
			if (value <= sentinel) return;
			addVal(sid, String(value, 2));
		};

		addMeasured(cfg::sensemap_id_sds_p1,             last_value_SDS_P1,   -1.0f);
		addMeasured(cfg::sensemap_id_sds_p2,             last_value_SDS_P2,   -1.0f);
		addMeasured(cfg::sensemap_id_temperature,        last_value_DHT_T,    -128.0f);
		addMeasured(cfg::sensemap_id_humidity,           last_value_DHT_H,    -1.0f);
		addMeasured(cfg::sensemap_id_bme280_temperature, last_value_BMX280_T, -128.0f);
		addMeasured(cfg::sensemap_id_bme280_humidity,    last_value_BME280_H, -1.0f);
		addMeasured(cfg::sensemap_id_bme280_pressure,    last_value_BMX280_P, -1.0f);
		if (!soil_raw_value_out_of_range[0])
		{
			float mean, stddev;
			soil_history_stats(0, mean, stddev);
			addVal(cfg::sensemap_id_soil_humidity, String(mean, 2));
			debug_log_status(F("Senden"), F("opensensemap Bodenfeuchte"), String(mean, 2) + F(" %"));
		}
		addVal(cfg::sensemap_id_pump_state,        String(pump_active_since_last_report[0] || PUMP_STATE[0] ? 1 : 0));
		{
			// Berechneter Wert, deshalb nicht ueber addMeasured: Er traegt keinen
			// Fehlwert, sondern ist entweder vorhanden oder gar nicht gebildet.
			bool korrigiert;
			const float rh_aussen = aussenfeuchte(korrigiert);
			if (rh_aussen >= 0.0f)
			{
				addVal(cfg::sensemap_id_outdoor_humidity, String(rh_aussen, 2));
			}
		}

		sensemap_data += "]";
		if (first)
		{
			// Kein einziger gueltiger Wert - eine leere Liste zu senden erzeugte nur
			// einen Fehlschlag und faelschlich den Eindruck eines Uebertragungsproblems.
			debug_log_status(F("Senden"), F("opensensemap"), F("uebersprungen, keine gültigen Werte"));
		}
		else
		{
			String sensemap_path(F("/boxes/"));
			sensemap_path += cfg::senseboxid;
			sensemap_path += F("/data");
			sende_einreihen(LoggerSensemap, F("opensensemap"), sensemap_data, 0, HOST_SENSEMAP, sensemap_path.c_str());
		}
	}

	if (cfg::send2fsapp)
	{
		sende_einreihen(LoggerFSapp, F("Server FS App"), data, 0, HOST_FSAPP, URL_FSAPP);
	}

	if (cfg::send2aircms)
	{
		unsigned long ts = millis() / 1000;
		String token = WiFi.macAddress();
		String aircms_data("L=");
		aircms_data += esp_chipid;
		aircms_data += "&t=";
		aircms_data += String(ts, DEC);
		aircms_data += F("&airrohr=");
		aircms_data += data;
		String aircms_url(FPSTR(URL_AIRCMS));
		aircms_url += hmac1(sha1Hex(token), aircms_data + token);

		sende_einreihen(Loggeraircms, F("aircms.online"), aircms_data, 0, HOST_AIRCMS, aircms_url.c_str());
	}

	if (cfg::send2influx)
	{
		RESERVE_STRING(data_4_influxdb, LARGE_STR);
		create_influxdb_string_from_data(data_4_influxdb, data);
		sende_einreihen(LoggerInflux, F("custom influx db"), data_4_influxdb, 0, cfg::host_influx, cfg::url_influx);
	}

	if (cfg::send2custom)
	{
		String data_to_send = data;
		data_to_send.remove(0, 1);
		String data_4_custom(F("{\"esp8266id\": \""));
		data_4_custom += esp_chipid;
		data_4_custom += "\", ";
		data_4_custom += data_to_send;
		sende_einreihen(LoggerCustom, F("custom api"), data_4_custom, 0, cfg::host_custom, cfg::url_custom);
	}

	if (cfg::send2csv)
	{
		debug_log_status(F("Senden"), F("CSV"), F("gestartet"));
		send_csv(data);
	}
}

/*****************************************************************
 * The Setup                                                     *
 *****************************************************************/

void setup(void)
{
	Debug.begin(9600); // Output to Serial at 9600 baud

	// [ZISTERNE-KRITISCH] Relaisausgaenge als Allererstes in den sicheren Zustand.
	// Zuvor wurden sie erst am Ende von setup() konfiguriert. Findet der ESP kein
	// WLAN, blockiert connectWifi() im AP-Modus bis zu zehn Minuten - in dieser Zeit
	// lag der Relaiseingang offen, und ein Low-aktives Modul kann dabei anziehen.
	pinMode(PUMP_1_PIN, OUTPUT);
	digitalWrite(PUMP_1_PIN, HIGH);
	pinMode(PUMP_2_PIN, OUTPUT);
	digitalWrite(PUMP_2_PIN, HIGH);
	PUMP_STATE[0] = false;
	PUMP_STATE[1] = false;

#if defined(ESP8266)
	esp_chipid = std::move(String(ESP.getChipId()));
	esp_mac_id = std::move(String(WiFi.macAddress().c_str()));
	esp_mac_id.replace(":", "");
	esp_mac_id.toLowerCase();
#endif
#if defined(ESP32)
	uint64_t chipid_num;
	chipid_num = ESP.getEfuseMac();
	esp_chipid = String((uint16_t)(chipid_num >> 32), HEX);
	esp_chipid += String((uint32_t)chipid_num, HEX);
#endif
	cfg::initNonTrivials(esp_chipid.c_str());
	WiFi.persistent(false);

	debug_outln_info(F("airRohr: " SOFTWARE_VERSION_STR "/"), String(CURRENT_LANG));

#if defined(ESP8266)
	if ((airrohr_selftest_failed = !ESP.checkFlashConfig() /* after 2.7.0 update: || !ESP.checkFlashCRC() */))
	{
		debug_outln_error(F("ERROR: SELF TEST FAILED!"));
		SOFTWARE_VERSION += F("-STF");
	}
#endif

	init_config(); 

	// Ausgangsregister der I2C-Pins auf Low, bevor der Wire-Treiber sie
	// uebernimmt (Begruendung bei i2c_bus_entsperren()). Ein Software-Neustart
	// setzt sie nicht zuverlaessig zurueck.
	pinMode(I2C_PIN_SDA, INPUT_PULLUP);
	pinMode(I2C_PIN_SCL, INPUT_PULLUP);
	digitalWrite(I2C_PIN_SDA, LOW);
	digitalWrite(I2C_PIN_SCL, LOW);
	Wire.begin(I2C_PIN_SDA, I2C_PIN_SCL);

if (cfg::npm_read)
	{
#if defined(ESP8266)
		serialNPM.begin(115200, SWSERIAL_8E1, PM_SERIAL_RX, PM_SERIAL_TX);
		serialNPM.enableIntTx(false);
#endif
#if defined(ESP32)
		serialNPM.begin(115200, SERIAL_8E1, PM_SERIAL_RX, PM_SERIAL_TX);
#endif
		Debug.println("Read Next PM... serialNPM 115200 8E1");
		serialNPM.setTimeout(400);
	}
else if (cfg::ips_read)
	{
//#define SERIAL_BUFFER_SIZE 256
#if defined(ESP8266)
		serialIPS.begin(115200, SWSERIAL_8N1, PM_SERIAL_RX, PM_SERIAL_TX);
		serialIPS.enableIntTx(false);
#endif
#if defined(ESP32)
		serialIPS.begin(115200, SERIAL_8N1, PM_SERIAL_RX, PM_SERIAL_TX);
#endif
		Debug.println("Read IPS... serialIPS 115200 8N1"); //will be set to 9600 8N1 afterwards
		serialIPS.setTimeout(900); //Which timeout?
	}
	else
	{
#if defined(ESP8266)
		serialSDS.begin(9600, SWSERIAL_8N1, PM_SERIAL_RX, PM_SERIAL_TX);
		serialSDS.enableIntTx(true);
#endif

#if defined(ESP32)
		serialSDS.begin(9600, SERIAL_8N1, PM_SERIAL_RX, PM_SERIAL_TX);
#endif
		Debug.println("No Next PM... serialSDS 9600 8N1");
		serialSDS.setTimeout((4 * 12 * 1000) / 9600);
	}

#if defined(WIFI_LoRa_32_V2)
	// reset the OLED display, e.g. of the heltec_wifi_lora_32 board
	pinMode(RST_OLED, OUTPUT);
	digitalWrite(RST_OLED, LOW);
	delay(50);
	digitalWrite(RST_OLED, HIGH);
#endif

	init_display();
	setupNetworkTime();
	connectWifi();
	setup_webserver();
	if (cfg::ota_password[0] != '\0')
	{
		// OTA stays off entirely unless a password is configured - an unauthenticated
		// ArduinoOTA listener would accept arbitrary firmware from anyone on the LAN.
		ArduinoOTA.setHostname(cfg::fs_ssid);
		ArduinoOTA.setPassword(cfg::ota_password);
		ArduinoOTA.onStart([]() { debug_outln_info(F("ArduinoOTA: Update-Anfrage angenommen, Start...")); });
		ArduinoOTA.onEnd([]() { debug_outln_info(F("ArduinoOTA: Update abgeschlossen, starte neu.")); });
		ArduinoOTA.onError([](ota_error_t error) {
			debug_outln_info(F("ArduinoOTA: Fehler Code "), String(error));
		});
		ArduinoOTA.begin();
		debug_outln_info(F("ArduinoOTA aktiv (WLAN-Firmware-Update per Passwort erlaubt)."));
	}
	else
	{
		debug_outln_info(F("ArduinoOTA deaktiviert (kein Passwort gesetzt)."));
	}
	createLoggerConfigs();
	debug_outln_info(F("\nChipId: "), esp_chipid);
	debug_outln_info(F("\nMAC Id: "), esp_mac_id);

	if (cfg::gps_read)
	{
#if defined(ESP8266)
		serialGPS = new SoftwareSerial;
		serialGPS->begin(9600, SWSERIAL_8N1, GPS_SERIAL_RX, GPS_SERIAL_TX, false, 128);
#endif
#if defined(ESP32)
		serialGPS->begin(9600, SERIAL_8N1, GPS_SERIAL_RX, GPS_SERIAL_TX);
#endif
		debug_outln_info(F("Read GPS..."));
		disable_unneeded_nmea();
	}

	// Watering pumps are active-low and remain off until their first automatic reading.
	pinMode(PUMP_1_PIN, OUTPUT);
	if (cfg::pump_manual == 1) {
		digitalWrite(PUMP_1_PIN, LOW);
		PUMP_STATE[0] = true;
		pump_active_since_last_report[0] = true;
	} else {
		digitalWrite(PUMP_1_PIN, HIGH);
		PUMP_STATE[0] = false;
	}
	if (second_pump_available())
	{
		pinMode(PUMP_2_PIN, OUTPUT);
		if (cfg::pump_2_manual == 1) {
			digitalWrite(PUMP_2_PIN, LOW);
			PUMP_STATE[1] = true;
			pump_active_since_last_report[1] = true;
		} else {
			digitalWrite(PUMP_2_PIN, HIGH);
			PUMP_STATE[1] = false;
		}
	}
	else
	{
		PUMP_STATE[1] = false;
	}

	powerOnTestSensors();
	logEnabledAPIs();
	logEnabledDisplays();

	delay(50);

	starttime = millis(); // store the start time
	last_update_attempt = time_point_device_start_ms = starttime;
	starttime_SOIL = starttime;
	if (cfg::npm_read)
	{
		last_display_millis = starttime_NPM = starttime;
	}
	else
	{
		last_display_millis = starttime_SDS = starttime;
	}
}

/*****************************************************************
 * And action                                                    *
 *****************************************************************/
void loop(void)
{
	unsigned long sleep = SLEEPTIME_MS;
	String result_PPD, result_SDS, result_PMS, result_HPM, result_NPM, result_IPS;
	String result_GPS, result_DNMS;

	act_micro = micros();
	act_milli = millis();
	update_automatic_pump_limits();
	send_now = msSince(starttime) > cfg::sending_intervall_ms;

	if (send_now)
	{
		sleep = 0;
	}

	// Wait at least 30s for each NTP server to sync
	if (!sntp_time_set && send_now &&
		msSince(time_point_device_start_ms) < 1000 * 2 * 30 + 5000)
	{
		debug_outln_info(F("NTP sync not finished yet, skipping send"));
		send_now = false;
		starttime = act_milli;
		sample_rounds_done = 0;
		vorperiode_merken();
		reset_averages();
		reset_soil_cycle();
	}

	sample_count++;
	if (last_micro != 0)
	{
		unsigned long diff_micro = act_micro - last_micro;
		UPDATE_MIN_MAX(min_micro, max_micro, diff_micro);
	}
	last_micro = act_micro;

	if (cfg::sps30_read && (!sps30_init_failed))
	{
		if ((msSince(starttime) - SPS30_read_timer) > SPS30_WAITING_AFTER_LAST_READ)
		{
			struct sps30_measurement sps30_values;
			int16_t ret_SPS30;

			SPS30_read_timer = msSince(starttime);

			ret_SPS30 = sps30_read_measurement(&sps30_values);
			++SPS30_read_counter;
			if (ret_SPS30 < 0)
			{
				debug_outln_info(F("SPS30 error reading measurement"));
				SPS30_read_error_counter++;
			}
			else
			{
				if (SPS_IS_ERR_STATE(ret_SPS30))
				{
					debug_outln_info(F("SPS30 measurements may not be accurate"));
					SPS30_read_error_counter++;
				}
				value_SPS30_P0 += sps30_values.mc_1p0;
				value_SPS30_P2 += sps30_values.mc_2p5;
				value_SPS30_P4 += sps30_values.mc_4p0;
				value_SPS30_P1 += sps30_values.mc_10p0;
				value_SPS30_N05 += sps30_values.nc_0p5;
				value_SPS30_N1 += sps30_values.nc_1p0;
				value_SPS30_N25 += sps30_values.nc_2p5;
				value_SPS30_N4 += sps30_values.nc_4p0;
				value_SPS30_N10 += sps30_values.nc_10p0;
				value_SPS30_TS += sps30_values.tps;
				++SPS30_measurement_count;
			}
		}
	}

	if (cfg::ppd_read)
	{
		fetchSensorPPD(result_PPD);
	}

	if (cfg::npm_read)
	{
		if ((msSince(starttime_NPM) > SAMPLETIME_NPM_MS) || send_now)
		{
			starttime_NPM = act_milli;
			fetchSensorNPM(result_NPM);
		}	
	}else if(cfg::ips_read)
	{
		if ((msSince(starttime_IPS) > SAMPLETIME_IPS_MS) || send_now)
		{
			starttime_IPS = act_milli;
			fetchSensorIPS(result_IPS);
		}	
	}
	else
	{
		if ((msSince(starttime_SDS) > SAMPLETIME_SDS_MS) || send_now)
		{
			starttime_SDS = act_milli;
			if (cfg::sds_read)
			{
				fetchSensorSDS(result_SDS);
			}

			if (cfg::pms_read)
			{
				fetchSensorPMS(result_PMS);
			}

			if (cfg::hpm_read)
			{
				fetchSensorHPM(result_HPM);
			}
		}
	}

	if (cfg::gps_read && !gps_init_failed)
	{
		// process serial GPS data..
		while (serialGPS->available() > 0)
		{
			gps.encode(serialGPS->read());
		}

		if ((msSince(starttime_GPS) > SAMPLETIME_GPS_MS) || send_now)
		{
			// getting GPS coordinates
			fetchSensorGPS(result_GPS);
			starttime_GPS = act_milli;
		}
	}

	// Messrunden gleichmaessig ueber die Sendeperiode verteilen und an deren Beginn
	// verankern. Ein freilaufender Takt driftet gegen die Sendeperiode, bis die letzte
	// Messung hinter den Sendezeitpunkt faellt - dann ginge ein Mittel aus wenigen oder
	// gar einer einzigen Messung hinaus. Runde k laeuft, sobald seit Periodenbeginn
	// k * sample_spacing_ms() vergangen sind; die letzte liegt damit um die Reserve vor
	// dem Senden. Die Pumpensteuerung laeuft in fetchSensorSoil() mit, ihre
	// Reaktionszeit ist also der Rundenabstand.
	unsigned long runde_faellig = msSince(starttime) / sample_spacing_ms();
	if (runde_faellig > averaging_count())
	{
		runde_faellig = averaging_count();
	}
	if (runde_faellig > sample_rounds_done)
	{
		// Nach einer Verzoegerung nicht jede versaeumte Runde nachholen - sie laegen
		// dicht beieinander, und der Mittelwert verlore seine zeitliche Streuung.
		// Lieber eine Messung weniger; der Zaehler auf der Werteseite zeigt es an.
		sample_rounds_done = (uint8_t)runde_faellig;
		if (cfg::soil_read)
		{
			fetchSensorSoil();
		}
		if (cfg::bmx280_read)
		{
			if (bmx280_init_failed)
			{
				bmx280_erneut_suchen();
			}
			if (!bmx280_init_failed)
			{
				fetchSensorBMX280();
			}
		}
		if (cfg::dht_read)
		{
			fetchSensorDHT();
		}
		// Erst nach beiden Sensoren, denn der Wert braucht den Dampfdruck des BME280
		// und die Temperatur des DHT22 aus derselben Runde.
		if (cfg::bmx280_read && (!bmx280_init_failed))
		{
			bool korrigiert;
			const float rh_aussen = aussenfeuchte(korrigiert);
			if (rh_aussen >= 0.0f)
			{
				debug_log_value(String(F("Außenluft")),
					korrigiert ? String(F("Luftfeuchte (Mittel berechnet)")) : String(F("Luftfeuchte (Mittel BME280)")),
					String(rh_aussen, 2), F("%"));
				// Trenner wie hinter den Sensorbloecken, damit der berechnete Wert nicht
				// an den Beginn der naechsten Messrunde rutscht.
				debug_outln_info(FPSTR(DBG_TXT_SEP));
			}
		}
	}


	if ((msSince(last_display_millis) > DISPLAY_UPDATE_INTERVAL_MS) &&
		(cfg::has_display || cfg::has_sh1106 || lcd_1602 || lcd_2004))
	{
		display_values();
		last_display_millis = act_milli;
	}

	server.handleClient();
	if (cfg::ota_password[0] != '\0')
	{
		ArduinoOTA.handle();
	}
	yield();

	// Hoechstens eine Sendung je Durchlauf, siehe sende_einreihen().
	if (!send_now)
	{
		sende_naechsten();
	}

	if (send_now)
	{
		sende_reste_verwerfen();
		last_signal_strength = WiFi.RSSI();
		RESERVE_STRING(data, LARGE_STR);
		data = FPSTR(data_first_part);
		RESERVE_STRING(result, MED_STR);

		if (cfg::ppd_read)
		{
			data += result_PPD;
			sendSensorCommunity(result_PPD, PPD_API_PIN, FPSTR(SENSORS_PPD42NS), "PPD_");
		}
		if (cfg::sds_read)
		{
			data += result_SDS;
			sendSensorCommunity(result_SDS, SDS_API_PIN, FPSTR(SENSORS_SDS011), "SDS_");
		}
		if (cfg::pms_read)
		{
			data += result_PMS;
			sendSensorCommunity(result_PMS, PMS_API_PIN, FPSTR(SENSORS_PMSx003), "PMS_");
		}
		if (cfg::hpm_read)
		{
			data += result_HPM;
			sendSensorCommunity(result_HPM, HPM_API_PIN, FPSTR(SENSORS_HPM), "HPM_");
		}
		if (cfg::npm_read)
		{
			data += result_NPM;
			sendSensorCommunity(result_NPM, NPM_API_PIN, FPSTR(SENSORS_NPM), "NPM_");
		}
		if (cfg::ips_read)
		{
			data += result_IPS;
			sendSensorCommunity(result_IPS, IPS_API_PIN, FPSTR(SENSORS_IPS), "IPS_");
		}
		if (cfg::sps30_read && (!sps30_init_failed))
		{
			fetchSensorSPS30(result);
			data += result;
			sendSensorCommunity(result, SPS30_API_PIN, FPSTR(SENSORS_SPS30), "SPS30_");
			result = emptyString;
		}
		if (cfg::dht_read)
		{
			appendDHTValues(result);
			data += result;
			result = emptyString;
		}
		if (cfg::soil_read)
		{
			appendSoilValues(data);
		}
		if (cfg::htu21d_read && (!htu21d_init_failed))
		{
			// getting temperature and humidity (optional)
			fetchSensorHTU21D(result);
			data += result;
			sendSensorCommunity(result, HTU21D_API_PIN, FPSTR(SENSORS_HTU21D), "HTU21D_");
			result = emptyString;
		}
		if (cfg::bmp_read && (!bmp_init_failed))
		{
			// getting temperature and pressure (optional)
			fetchSensorBMP(result);
			data += result;
			sendSensorCommunity(result, BMP_API_PIN, FPSTR(SENSORS_BMP180), "BMP_");
			result = emptyString;
		}
		if (cfg::bmx280_read && (!bmx280_init_failed))
		{
			// getting temperature, humidity and pressure (optional)
			appendBMX280Values(result);
			data += result;
			if (bmx280.sensorID() == BME280_SENSOR_ID)
			{
				sendSensorCommunity(result, BME280_API_PIN, FPSTR(SENSORS_BME280), "BME280_");
			}
			else
			{
				sendSensorCommunity(result, BMP280_API_PIN, FPSTR(SENSORS_BMP280), "BMP280_");
			}
			result = emptyString;
		}
		// Aussenluftfeuchte aus beiden Sensoren. Geht nur mit dem Datensatz an die
		// optionalen Ziele (u. a. InfluxDB), nicht an sensor.community.
		appendAussenfeuchte(data);
		if (cfg::sht3x_read && (!sht3x_init_failed))
		{
			// getting temperature and humidity (optional)
			fetchSensorSHT3x(result);
			data += result;
			sendSensorCommunity(result, SHT3X_API_PIN, FPSTR(SENSORS_SHT3X), "SHT3X_");
			result = emptyString;
		}
		if (cfg::scd30_read && (!scd30_init_failed))
		{
			// getting temperature and humidity (optional)
			fetchSensorSCD30(result);
			data += result;
			sendSensorCommunity(result, SCD30_API_PIN, FPSTR(SENSORS_SCD30), "SCD30_");
			result = emptyString;
		}
		if (cfg::ds18b20_read)
		{
			// getting temperature (optional)
			fetchSensorDS18B20(result);
			data += result;
			sendSensorCommunity(result, DS18B20_API_PIN, FPSTR(SENSORS_DS18B20), "DS18B20_");
			result = emptyString;
		}
		if (cfg::dnms_read && (!dnms_init_failed))
		{
			// getting noise measurement values from dnms (optional)
			fetchSensorDNMS(result);
			data += result;
			sendSensorCommunity(result, DNMS_API_PIN, FPSTR(SENSORS_DNMS), "DNMS_");
			result = emptyString;
		}
		if (cfg::gps_read)
		{
			data += result_GPS;
			sendSensorCommunity(result_GPS, GPS_API_PIN, F("GPS"), "GPS_");
			result = emptyString;
		}
		add_Value2Json(data, F("samples"), String(sample_count));
		add_Value2Json(data, F("min_micro"), String(min_micro));
		add_Value2Json(data, F("max_micro"), String(max_micro));
		add_Value2Json(data, F("interval"), String(cfg::sending_intervall_ms));
		add_Value2Json(data, F("signal"), String(last_signal_strength));

		if ((unsigned)(data.lastIndexOf(',') + 1) == data.length())
		{
			data.remove(data.length() - 1);
		}
		data += "]}";
		debug_outln_verbose(F("Data to send: "), data);
		yield();

		sendDataToOptionalApis(data);

		// All consumers for this reporting cycle (sensor.community/madavi/sensemap/etc.) have
		// now read pump_active_since_last_report while building their payloads - safe to
		// clear until the next pump activation.
		pump_active_since_last_report[0] = false;
		pump_active_since_last_report[1] = false;

		// reconnect to WiFi if disconnected
		if (WiFi.status() != WL_CONNECTED)
		{
			debug_outln_info(F("Connection lost, reconnecting "));
			WiFi_error_count++;
			WiFi.reconnect();
			waitForWifiToConnect(20);
		}

		// Der turnusmaessige Neustart folgt erst nach der letzten Sendung, siehe
		// sende_abschliessen(). Gibt es nichts zu senden, sofort.
		if (sende_auftraege.empty())
		{
			sende_abschliessen();
		}

		// time for a OTA attempt?
		if (msSince(last_update_attempt) > PAUSE_BETWEEN_UPDATE_ATTEMPTS_MS)
		{
			twoStageOTAUpdate();
			last_update_attempt = act_milli;
		}

		// Resetting for next sampling
		last_data_string = std::move(data);
		lowpulseoccupancyP1 = 0;
		lowpulseoccupancyP2 = 0;
		sample_count = 0;
		last_micro = 0;
		min_micro = 1000000000;
		max_micro = 0;
		// Feste Periodenlaenge: Der naechste Beginn wird aus dem bisherigen abgeleitet,
		// nicht aus der aktuellen Zeit. Frueher stand hier millis(), wodurch die Dauer des
		// Sendens und der OTA-Pruefung jede Periode verlaengerte - gemessen 64,3 s statt
		// der eingestellten 60 s.
		starttime += cfg::sending_intervall_ms;
		// Liegt der abgeleitete Beginn bereits eine volle Periode zurueck, das Versaeumte
		// nicht nachholen - sonst folgte eine Serie von Sofortsendungen.
		if (msSince(starttime) > cfg::sending_intervall_ms)
		{
			starttime = millis();
		}
		sample_rounds_done = 0;
		vorperiode_merken();
		reset_averages();
		reset_soil_cycle();
		count_sends++;
	}

#if defined(ESP8266)
	MDNS.update();
	if (cfg::npm_read)
	{
		serialNPM.perform_work();
	}
	else
	{
		serialSDS.perform_work();
	}

#endif

	// Sleep if all of the tasks have an event in the future. The chip can then
	// enter a lower power mode.
	if (cfg::powersave) {
		delay(sleep);
	}

	if (sample_count % 500 == 0)
	{
		//		Serial.println(ESP.getFreeHeap(),DEC);
	}
}
