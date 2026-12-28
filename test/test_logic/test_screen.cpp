// When the screen dims and turns off, and which news from the printers wakes it.
#include "support.h"
#include "tests.h"

#include "bambuddy/fleet_watch.h"
#include "platform/screen_prefs.h"

static void light_is(Light want, const ScreenPrefs &p, uint32_t seconds)
{
  TEST_ASSERT_EQUAL((int)want, (int)screen_light(p, seconds * 1000));
}

static void test_screen_dims_then_turns_off()
{
  ScreenPrefs p;
  light_is(Light::Bright, p, 60);
  light_is(Light::Dim, p, 61);
  light_is(Light::Dim, p, 300);
  light_is(Light::Off, p, 301);
  p.dim = false;
  light_is(Light::Bright, p, 300);
  light_is(Light::Off, p, 301);
  p.off = false;
  light_is(Light::Bright, p, 1000000);
  p.dim = true;
  light_is(Light::Dim, p, 1000000);
}

static void test_screen_times_step_and_stop_at_the_ends()
{
  TEST_ASSERT_EQUAL(30, dim_time(60, -1));
  TEST_ASSERT_EQUAL(30, dim_time(30, -1));
  TEST_ASSERT_EQUAL(180, dim_time(120, 1));
  TEST_ASSERT_EQUAL(180, dim_time(180, 1));
  TEST_ASSERT_EQUAL(300, off_time(300, -1));
  TEST_ASSERT_EQUAL(600, off_time(300, 1));
  TEST_ASSERT_EQUAL(1800, off_time(1800, 1));
  char text[12];
  format_screen_time(text, sizeof(text), 30);
  TEST_ASSERT_EQUAL_STRING("30 sec", text);
  format_screen_time(text, sizeof(text), 1800);
  TEST_ASSERT_EQUAL_STRING("30 min", text);
}

static void test_screen_times_not_on_offer_become_the_usual()
{
  ScreenPrefs p;
  p.off = false;
  p.dimAfter = 0;
  p.offAfter = 7;
  p = valid_screen_prefs(p);
  TEST_ASSERT_EQUAL(60, p.dimAfter);
  TEST_ASSERT_EQUAL(300, p.offAfter);
  TEST_ASSERT_FALSE(p.off);
}

static bool fleet_says(FleetWatch &w, PrinterPill pill)
{
  Roster r;
  r.known = true;
  r.count = 1;
  r.printers[0].id = 7;
  r.printers[0].pill = pill;
  return fleet_needs_someone(w, r);
}

static void test_fleet_news()
{
  FleetWatch w;
  TEST_ASSERT_FALSE(fleet_says(w, PrinterPill::Error)); // so when first seen
  TEST_ASSERT_FALSE(fleet_says(w, PrinterPill::Printing));
  TEST_ASSERT_TRUE(fleet_says(w, PrinterPill::Paused));
  TEST_ASSERT_FALSE(fleet_says(w, PrinterPill::Paused));
  TEST_ASSERT_FALSE(fleet_says(w, PrinterPill::Offline)); // off the network, and back as it was
  TEST_ASSERT_FALSE(fleet_says(w, PrinterPill::Paused));
  TEST_ASSERT_FALSE(fleet_says(w, PrinterPill::Printing));
  TEST_ASSERT_FALSE(fleet_says(w, PrinterPill::Offline)); // finished while it was away
  TEST_ASSERT_TRUE(fleet_says(w, PrinterPill::Idle));
  TEST_ASSERT_TRUE(fleet_says(w, PrinterPill::Error));
  TEST_ASSERT_FALSE(fleet_says(w, PrinterPill::Idle)); // the error was cleared
  TEST_ASSERT_FALSE(fleet_needs_someone(w, Roster())); // a list that isn't known says nothing
  TEST_ASSERT_TRUE(fleet_says(w, PrinterPill::Error));
}

void run_screen_tests()
{
  RUN_TEST(test_screen_dims_then_turns_off);
  RUN_TEST(test_screen_times_step_and_stop_at_the_ends);
  RUN_TEST(test_screen_times_not_on_offer_become_the_usual);
  RUN_TEST(test_fleet_news);
}
