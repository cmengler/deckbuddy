// Moving between screens.
#include "support.h"
#include "tests.h"

#include <string>

#include "ui/navigator.h"

static std::string navLog;

static void nav_moved() { navLog += "moved "; }

static const Screen navHome = {[]() { navLog += "home+ "; }, [](const Snapshot &, const Roster &) { navLog += "home. "; },
                               [](bool now) { navLog += now ? "home-now " : "home- "; }, nullptr, false};

static const Screen navTasks = {[]() { navLog += "task+ "; }, [](const Snapshot &, const Roster &) { navLog += "task. "; },
                                [](bool now) { navLog += now ? "task-now " : "task- "; },
                                [](const Snapshot &, const Roster &) { return true; }, true};

static void nav_start()
{
  nav_begin(nav_moved);
  nav_add(ScreenId::Home, navHome);
  nav_add(ScreenId::Maintenance, navTasks);
  navLog = "";
}

static void test_nav_leaving_a_screen_closes_it_once()
{
  nav_start();
  nav_open(ScreenId::Home);
  TEST_ASSERT_TRUE(nav_showing(ScreenId::Home));
  nav_open(ScreenId::Status);
  nav_clear(true);
  TEST_ASSERT_EQUAL_STRING("moved home+ home- moved ", navLog.c_str());
  TEST_ASSERT_TRUE(nav_current() == ScreenId::Status);
}

static void test_nav_a_lingering_screen_goes_with_the_next_draw()
{
  nav_start();
  nav_open(ScreenId::Maintenance);
  nav_clear(true); // it is the one on show
  nav_open(ScreenId::Home);
  TEST_ASSERT_EQUAL_STRING("moved task+ moved home+ ", navLog.c_str());
  nav_clear(true);
  nav_clear(true);
  TEST_ASSERT_EQUAL_STRING("moved task+ moved home+ task-now ", navLog.c_str());
}

static void test_nav_only_the_screen_on_show_is_drawn_and_ticked()
{
  static Snapshot s;
  static Roster r;
  nav_start();
  TEST_ASSERT_FALSE(nav_tick(s, r)); // the status screen has neither
  nav_draw(s, r);
  TEST_ASSERT_EQUAL_STRING("", navLog.c_str());
  nav_show(ScreenId::Maintenance); // back to it as it was: not opened afresh
  TEST_ASSERT_TRUE(nav_tick(s, r));
  nav_draw(s, r);
  nav_open(ScreenId::Home);
  TEST_ASSERT_FALSE(nav_tick(s, r));
  TEST_ASSERT_EQUAL_STRING("moved task. moved home+ ", navLog.c_str());
}

void run_navigator_tests()
{
  RUN_TEST(test_nav_leaving_a_screen_closes_it_once);
  RUN_TEST(test_nav_a_lingering_screen_goes_with_the_next_draw);
  RUN_TEST(test_nav_only_the_screen_on_show_is_drawn_and_ticked);
}
