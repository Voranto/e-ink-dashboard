#pragma once
#include <stdint.h>
namespace WeatherIcons16 {

  #include "icons/weather/16/sun.xbm"
  #include "icons/weather/16/moon.xbm"
  #include "icons/weather/16/cloud_sun.xbm"
  #include "icons/weather/16/cloud_moon.xbm"
  #include "icons/weather/16/cloud.xbm"
  #include "icons/weather/16/clouds.xbm"
  #include "icons/weather/16/rain1.xbm"
  #include "icons/weather/16/rain1_sun.xbm"
  #include "icons/weather/16/rain1_moon.xbm"
  #include "icons/weather/16/lightning.xbm"
  #include "icons/weather/16/snow.xbm"
  #include "icons/weather/16/cloud_wind.xbm"
  // Every 30 minutes

  struct WeatherIcon {
    const char* code;
    const uint8_t* bits;
    int width;
    int height;
  };

  // Map all 18 OpenWeatherMap codes to your .xbm variables
  const WeatherIcon iconTable[] = {
    {"01d", sun_bits, sun_width, sun_height},
    {"01n", moon_bits, moon_width, moon_height},
    {"02d", cloud_sun_bits, cloud_sun_width, cloud_sun_height},
    {"02n", cloud_moon_bits, cloud_moon_width, cloud_moon_height},
    {"03d", cloud_bits, cloud_width, cloud_height},
    {"03n", cloud_bits, cloud_width, cloud_height},
    {"04d", clouds_bits, clouds_width, clouds_height},
    {"04n", clouds_bits, clouds_width, clouds_height},
    {"09d", rain1_bits, rain1_width, rain1_height},
    {"09n", rain1_bits, rain1_width, rain1_height},
    {"10d", rain1_sun_bits, rain1_sun_width, rain1_sun_height},
    {"10n", rain1_moon_bits, rain1_moon_width, rain1_moon_height},
    {"11d", lightning_bits, lightning_width, lightning_height},
    {"11n", lightning_bits, lightning_width, lightning_height},
    {"13d", snow_bits, snow_width, snow_height},
    {"13n", snow_bits, snow_width, snow_height},
    {"50d", cloud_wind_bits, cloud_wind_width, cloud_wind_height},
    {"50n", cloud_wind_bits, cloud_wind_width, cloud_wind_height},
    // TODO: A couple icons are missing
  };
}

namespace WeatherIcons32 {
  #include "icons/weather/32/sun.xbm"
  #include "icons/weather/32/moon.xbm"
  #include "icons/weather/32/cloud_sun.xbm"
  #include "icons/weather/32/cloud_moon.xbm"
  #include "icons/weather/32/cloud.xbm"
  #include "icons/weather/32/clouds.xbm"
  #include "icons/weather/32/rain1.xbm"
  #include "icons/weather/32/rain1_sun.xbm"
  #include "icons/weather/32/rain1_moon.xbm"
  #include "icons/weather/32/lightning.xbm"
  #include "icons/weather/32/snow.xbm"
  #include "icons/weather/32/cloud_wind.xbm"

  struct WeatherIcon {
    const char* code;
    const uint8_t* bits;
    int width;
    int height;
  };

  // Map all 18 OpenWeatherMap codes to 32px .xbm variables
  inline constexpr WeatherIcon iconTable[] = {
    {"01d", sun_bits, sun_width, sun_height},
    {"01n", moon_bits, moon_width, moon_height},
    {"02d", cloud_sun_bits, cloud_sun_width, cloud_sun_height},
    {"02n", cloud_moon_bits, cloud_moon_width, cloud_moon_height},
    {"03d", cloud_bits, cloud_width, cloud_height},
    {"03n", cloud_bits, cloud_width, cloud_height},
    {"04d", clouds_bits, clouds_width, clouds_height},
    {"04n", clouds_bits, clouds_width, clouds_height},
    {"09d", rain1_bits, rain1_width, rain1_height},
    {"09n", rain1_bits, rain1_width, rain1_height},
    {"10d", rain1_sun_bits, rain1_sun_width, rain1_sun_height},
    {"10n", rain1_moon_bits, rain1_moon_width, rain1_moon_height},
    {"11d", lightning_bits, lightning_width, lightning_height},
    {"11n", lightning_bits, lightning_width, lightning_height},
    {"13d", snow_bits, snow_width, snow_height},
    {"13n", snow_bits, snow_width, snow_height},
    {"50d", cloud_wind_bits, cloud_wind_width, cloud_wind_height},
    {"50n", cloud_wind_bits, cloud_wind_width, cloud_wind_height},
  };
} // namespace WeatherIcons32

namespace WeatherIcons64 {
  #include "icons/weather/64/01d.xbm"
  #include "icons/weather/64/01n.xbm"
  #include "icons/weather/64/02d.xbm"
  #include "icons/weather/64/02n.xbm"
  #include "icons/weather/64/03d.xbm"
  #include "icons/weather/64/03n.xbm"
  #include "icons/weather/64/04d.xbm"
  #include "icons/weather/64/04n.xbm"
  #include "icons/weather/64/09d.xbm"
  #include "icons/weather/64/09n.xbm"
  #include "icons/weather/64/10d.xbm"
  #include "icons/weather/64/10n.xbm"
  #include "icons/weather/64/11d.xbm"
  #include "icons/weather/64/11n.xbm"
  #include "icons/weather/64/13d.xbm"
  #include "icons/weather/64/13n.xbm"
  #include "icons/weather/64/50d.xbm"
  #include "icons/weather/64/50n.xbm"

  struct WeatherIcon {
    const char* code;
    const uint8_t* bits;
    int width;
    int height;
  };

  inline const WeatherIcon iconTable[] = {
    {"01d", owm_01d_64_bits, owm_01d_64_width, owm_01d_64_height},
    {"01n", owm_01n_64_bits, owm_01n_64_width, owm_01n_64_height},
    {"02d", owm_02d_64_bits, owm_02d_64_width, owm_02d_64_height},
    {"02n", owm_02n_64_bits, owm_02n_64_width, owm_02n_64_height},
    {"03d", owm_03d_64_bits, owm_03d_64_width, owm_03d_64_height},
    {"03n", owm_03n_64_bits, owm_03n_64_width, owm_03n_64_height},
    {"04d", owm_04d_64_bits, owm_04d_64_width, owm_04d_64_height},
    {"04n", owm_04n_64_bits, owm_04n_64_width, owm_04n_64_height},
    {"09d", owm_09d_64_bits, owm_09d_64_width, owm_09d_64_height},
    {"09n", owm_09n_64_bits, owm_09n_64_width, owm_09n_64_height},
    {"10d", owm_10d_64_bits, owm_10d_64_width, owm_10d_64_height},
    {"10n", owm_10n_64_bits, owm_10n_64_width, owm_10n_64_height},
    {"11d", owm_11d_64_bits, owm_11d_64_width, owm_11d_64_height},
    {"11n", owm_11n_64_bits, owm_11n_64_width, owm_11n_64_height},
    {"13d", owm_13d_64_bits, owm_13d_64_width, owm_13d_64_height},
    {"13n", owm_13n_64_bits, owm_13n_64_width, owm_13n_64_height},
    {"50d", owm_50d_64_bits, owm_50d_64_width, owm_50d_64_height},
    {"50n", owm_50n_64_bits, owm_50n_64_width, owm_50n_64_height},
  };
} // namespace WeatherIcons64