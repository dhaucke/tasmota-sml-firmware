/*
  user_config_override.h - Tasmota SML firmware build recipe

  This is the ONLY change made on top of a stock, unmodified upstream Tasmota
  checkout. It enables Tasmota's Script feature (USE_SCRIPT), which is off by
  default in every official Tasmota build, so an IR smart-meter reading head
  (e.g. Hichi) can run the SML "sensor53" script described at
  https://github.com/dhaucke/ha-tasmota-sml — no forked/patched Tasmota source,
  just this one config file layered onto whatever Tasmota release CI pulls.

  See https://github.com/arendst/Tasmota/blob/master/tasmota/user_config_override_sample.h
  for the full list of what's overridable this way.
*/

#ifndef _USER_CONFIG_OVERRIDE_H_
#define _USER_CONFIG_OVERRIDE_H_

// -- Script support --------------------------------
// Off by default in stock Tasmota (+36k code). Needed for the SML "sensor53"
// script that decodes a German smart meter's SML/D0 telegram into the
// standard ENERGY block that ha-tasmota-sml reads.
//
// Tasmota hard-forbids having USE_RULES and USE_SCRIPT on at the same time
// (my_user_config.h: "Select either USE_RULES or USE_SCRIPT. They can't both
// be used at the same time") — confirmed by a real build failure, not just a
// flash-space tradeoff. So ha-tasmota-sml's Rule-based push mode can never
// work on this firmware; it correctly falls back to polling instead.
#undef USE_RULES

#ifndef USE_SCRIPT
#define USE_SCRIPT
#endif

#endif  // _USER_CONFIG_OVERRIDE_H_
