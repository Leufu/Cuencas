
struct Peripheral_init{
	const char* name;
	bool activated;
};

static Peripheral_init Peripheral_array[]=
{
	{"RTC_ini",false},
	{"ADS_ini",false}
};

// Creacion de bool para saber si se inicio correctamente cada periferico del MCU
bool RTC_init =false;
bool ADS_init =false;
bool SD1_init =false;
bool SD2_init =false;
bool Wifi_init=false;
bool Mqtt_init=false;

//Variables para conocer el numero de perifericos iniciados
const int number_of_success= 7;
static int number_of_init=0;
