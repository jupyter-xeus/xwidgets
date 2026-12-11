/***************************************************************************
 * Copyright (c) 2016, Johan Mabille and Sylvain Corlay                     *
 *                                                                          *
 * Distributed under the terms of the BSD 3-Clause License.                 *
 *                                                                          *
 * The full license is in the file LICENSE, distributed with this software. *
 ****************************************************************************/

#include <cstddef>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include <doctest/doctest.h>

#include "xwidgets/xall.hpp"

namespace xw
{
    TEST_SUITE("xwidgets")
    {
        TEST_CASE("box")
        {
            hbox hb;
            slider<double> s1, s2, s3;
            hb.add(s1);
            hb.add(s2);
            hb.add(s3);
            REQUIRE_EQ(3u, hb.children().size());
            hb.remove(s1);
            REQUIRE_EQ(2u, hb.children().size());
            hb.clear();
            REQUIRE_EQ(0u, hb.children().size());
        }

        TEST_CASE("hbox")
        {
            hbox hb;
            slider<double> s1, s2;
            hb.add(s1);
            hb.add(s2);

            auto s3 = std::make_shared<slider<double>>();
            hb.add(s3);
        }

        TEST_CASE("vbox")
        {
            vbox vb;
            slider<double> s1, s2;
            vb.add(s1);
            vb.add(s2);

            auto s3 = std::make_shared<slider<double>>();
            vb.add(s3);
        }

        TEST_CASE("button_style")
        {
            button_style bs;
            bs.button_color = "red";
            bs.font_weight = "10";
            CHECK_EQ("red", bs.button_color());
            CHECK_EQ("10", bs.font_weight());
        }

        TEST_CASE("button")
        {
            button b;
            b.tooltip = "tooltip";
            b.disabled = true;
            b.icon = "icon";
            CHECK_EQ("tooltip", b.tooltip());
            CHECK_EQ(true, b.disabled());
            CHECK_EQ("icon", b.icon());
        }

        TEST_CASE("checkbox")
        {
            checkbox c;
            c.indent = true;
            CHECK_EQ(true, c.indent());
        }

        TEST_CASE("checkbox.style")
        {
            checkbox c;
            c.style = checkbox_style::initialize();
            c.style().background = "black";
            c.style().description_width = "3";
            c.style().finalize();
            REQUIRE_EQ("black", c.style().background());
            REQUIRE_EQ("3", c.style().description_width());

            c.style().description_width = "50";
            REQUIRE_EQ("50", c.style().description_width());
        }

        TEST_CASE("html")
        {
            html h;
            h.description = "description";
            CHECK_EQ("description", h.description());
        }

        TEST_CASE("label")
        {
            label l;
            l.description = "description";
            CHECK_EQ("description", l.description());
        }

        TEST_CASE("layout")
        {
            layout l;
            l.bottom = "bottom";
            CHECK_EQ("bottom", l.bottom());
        }

        TEST_CASE("number")
        {
            number<double> n;
            n.value = 12.;
            CHECK_EQ(12., n.value());
        }

        TEST_CASE("number_bounded")
        {
            number_bounded<double> n;
            n.max = 10.;
            CHECK_EQ(n.max(), 10.);
            n.value = n.max() + 1.;
            CHECK_EQ(n.max(), n.value());
            n.value = n.min() - 1.;
            CHECK_EQ(n.min(), n.value());
            CHECK_THROWS_AS(n.min = n.max() + 1., std::runtime_error);
            CHECK_THROWS_AS(n.max = n.min() - 1., std::runtime_error);
        }

        TEST_CASE("number_bounded_initialize")
        {
            auto n = number_bounded<double>::initialize().finalize();
            n.max = 10.;
            CHECK_EQ(n.max(), 10.);
            n.value = n.max() + 1.;
            CHECK_EQ(n.max(), n.value());
            n.value = n.min() - 1.;
            CHECK_EQ(n.min(), n.value());
            CHECK_THROWS_AS(n.min = n.max() + 1., std::runtime_error);
            CHECK_THROWS_AS(n.max = n.min() - 1., std::runtime_error);
        }

        TEST_CASE("number_bounded_copy_and_move")
        {
            number_bounded<double> n;
            n.max = 10.;

            auto check_validators = [](number_bounded<double>& w)
            {
                w.value = w.max() + 1.;
                CHECK_EQ(w.max(), w.value());
                w.value = w.min() - 1.;
                CHECK_EQ(w.min(), w.value());
                CHECK_THROWS_AS(w.min = w.max() + 1., std::runtime_error);
                CHECK_THROWS_AS(w.max = w.min() - 1., std::runtime_error);
            };

            number_bounded<double> n_copy(n);
            check_validators(n_copy);

            number_bounded<double> n_move(std::move(n));
            check_validators(n_move);

            number_bounded<double> n_copy_assign;
            n_copy_assign = n_copy;
            check_validators(n_copy_assign);

            auto& self_copy_ref = n_copy_assign;
            n_copy_assign = self_copy_ref;
            check_validators(n_copy_assign);

            number_bounded<double> n_move_assign;
            n_move_assign = std::move(n_move);
            check_validators(n_move_assign);
        }

        TEST_CASE("password")
        {
            password p;
            p.description = "description";
            CHECK_EQ("description", p.description());
        }

        TEST_CASE("play")
        {
            play p;
            p.interval = 15;
            CHECK_EQ(15, p.interval());
        }

        TEST_CASE("progress_style")
        {
            progress_style p;
            p.description_width = "40px";
            CHECK_EQ("40px", p.description_width());
        }

        TEST_CASE("progress")
        {
            progress<double> p;
            p.orientation = "vertical";
            CHECK_EQ("vertical", p.orientation());
        }

        TEST_CASE("slider_style")
        {
            slider_style s;
            s.description_width = "40px";
            CHECK_EQ("40px", s.description_width());
        }

        TEST_CASE("slider")
        {
            slider<double> s;
            s.value = 2.0;
            CHECK_EQ(2., s.value());
        }

        TEST_CASE("slider_observe")
        {
            slider<double> s;
            bool observed = false;
            double observed_value = 0.0;

            CHECK_EQ("value", s.value.name());

            s.observe<decltype(s)>(
                s.value.name(),
                [&](auto& w)
                {
                    observed = true;
                    observed_value = w.value;
                }
            );

            // Initial assignment should trigger observer
            s.value = 5.0;
            CHECK_EQ(true, observed);
            CHECK_EQ(5.0, observed_value);

            // Reset and try again
            observed = false;
            s.value = 10.0;
            CHECK_EQ(true, observed);
            CHECK_EQ(10.0, observed_value);
        }

        TEST_CASE("slider_initialize_finalize")
        {
            auto slider1 = slider<double>::initialize();
            slider1.min = -1.0;
            slider1.max = 1.0;
            slider1.description = "Another slider";
            slider1.finalize();
            CHECK_EQ("Another slider", slider1.description());
            CHECK_EQ(-1.0, slider1.min());
            CHECK_EQ(1.0, slider1.max());

            auto slider2 = slider<double>::initialize().finalize();
            slider2.max = 10.0;
            slider2.value = 20.0;
            CHECK_EQ(10.0, slider2.value());
            CHECK_THROWS_AS(slider2.orientation = "invalid", std::runtime_error);
            CHECK_THROWS_AS(slider2.behavior = "invalid", std::runtime_error);

            auto gen = slider<double>::initialize();
            const slider<double>* observed_owner = nullptr;
            double observed_value = 0.0;
            gen.observe<slider<double>>(
                gen.value.name(),
                [&](slider<double>& w)
                {
                    observed_owner = &w;
                    observed_value = w.value();
                }
            );
            gen.validate<slider<double>, double>(
                gen.value.name(),
                [](slider<double>&, double& proposal)
                {
                    if (proposal > 50.0)
                    {
                        throw std::runtime_error("value exceeds custom limit");
                    }
                }
            );
            auto slider3 = std::move(gen).finalize();
            slider3.value = 42.0;
            CHECK_EQ(&slider3, observed_owner);
            CHECK_EQ(42.0, observed_value);
            CHECK_THROWS_AS(slider3.value = 60.0, std::runtime_error);
        }

        TEST_CASE("slider_copy_generator")
        {
            auto gen = slider<double>::initialize();
            gen.max = 50.0;

            // Copy construction of a generator yields a generator
            auto gen_copy = gen;
            gen_copy.max = 10.0;
            gen_copy.description = "copied generator";
            gen_copy.finalize();
            CHECK_EQ(10.0, gen_copy.max());
            CHECK_EQ("copied generator", gen_copy.description());
            CHECK_EQ(50.0, gen.max());

            // Copy assignment from a generator yields a generator
            slider<double> assigned;
            assigned = gen;
            assigned.min = -5.0;
            assigned.finalize();
            CHECK_EQ(-5.0, assigned.min());
            CHECK_EQ(50.0, assigned.max());

            // Copy assignment from a finalized widget to a generator
            auto gen2 = slider<double>::initialize();
            gen2 = gen_copy;
            CHECK_EQ(10.0, gen2.max());
            gen2.finalize();
            CHECK_EQ(10.0, gen2.max());
        }

        TEST_CASE("slider_change_val_print")
        {
            slider<double> slider2;

            std::ostringstream oss;
            auto* old_buf = std::cout.rdbuf(oss.rdbuf());  // redirect cout

            slider2.observe(
                slider2.value.name(),
                std::function<void(slider<double>&)>(
                    [&](slider<double>& s)
                    {
                        std::cout << "The slider current value is " << s.value << std::endl;
                    }
                )
            );

            slider2.value = 50.0;
            std::cout.rdbuf(old_buf);  // restore cout

            auto out = oss.str();

            // Make sure this is printed only once
            CHECK_EQ(out, "The slider current value is 50\n");
        }

        TEST_CASE("text")
        {
            text t;
            t.disabled = true;
            CHECK_EQ(true, t.disabled());
        }

        TEST_CASE("textarea")
        {
            textarea t;
            t.disabled = true;
            CHECK_EQ(true, t.disabled());
        }

        TEST_CASE("togglebutton")
        {
            togglebutton t;
            t.tooltip = "tooltip";
            CHECK_EQ("tooltip", t.tooltip());
        }

        TEST_CASE("togglebuttons")
        {
            togglebuttons tb(std::vector<std::string>({"foo", "bar", "baz"}), "foo");
            CHECK_EQ("foo", tb.value());
            tb._options_labels = std::vector<std::string>({"baz", "taz"});
            tb.value = "taz";
            CHECK_EQ("taz", tb.value());
        }

        TEST_CASE("dropdown")
        {
            dropdown dd(std::vector<std::string>({"Banana", "Apple", "Orange"}), "Apple");
            CHECK_EQ("Apple", dd.value());
            dd.value = "Banana";
            CHECK_EQ("Banana", dd.value());
        }

        TEST_CASE("dropdown_initialize")
        {
            auto dd = dropdown::initialize(std::vector<std::string>({"Banana", "Apple", "Orange"}), "Apple")
                          .finalize();
            CHECK_EQ("Apple", dd.value());
            CHECK_THROWS_AS(dd.value = "Pear", std::runtime_error);
            dd.value = "Orange";
            CHECK_EQ(2u, dd.index());
            dd.index = 0u;
            CHECK_EQ("Banana", dd.value());
        }

        TEST_CASE("radiobuttons")
        {
            radiobuttons rb(std::vector<std::string>({"foo", "bar"}), "foo");
            CHECK_EQ("foo", rb.value());
            rb.value = "bar";
            CHECK_EQ("bar", rb.value());
        }

        TEST_CASE("select")
        {
            select sel(std::vector<std::string>({"foo", "bar"}), "foo");
            sel.rows = 3;
            CHECK_EQ("foo", sel.value());
            CHECK_EQ(3, sel.rows());
            sel.value = "bar";
            CHECK_EQ("bar", sel.value());
        }

        TEST_CASE("select_multiple")
        {
            select_multiple mul_sel(std::vector<std::string>({"foo", "bar"}));
            CHECK_EQ(std::vector<std::string>{}, mul_sel.value());
            mul_sel.value = std::vector<std::string>({"foo", "bar"});
            CHECK_EQ(std::vector<std::string>({"foo", "bar"}), mul_sel.value());
        }

        TEST_CASE("select_multiple_initialize")
        {
            auto mul_sel = select_multiple::initialize(std::vector<std::string>({"foo", "bar", "baz"})).finalize();
            CHECK_EQ(std::vector<std::string>{}, mul_sel.value());
            CHECK_THROWS_AS(mul_sel.value = std::vector<std::string>({"invalid"}), std::runtime_error);
            mul_sel.value = std::vector<std::string>({"foo", "baz"});
            CHECK_EQ(std::vector<std::size_t>({0u, 2u}), mul_sel.index());
            mul_sel.index = std::vector<std::size_t>({1u});
            CHECK_EQ(std::vector<std::string>({"bar"}), mul_sel.value());
        }

        TEST_CASE("select_slider")
        {
            selectionslider sslid(std::vector<std::string>({"foo", "bar", "baz", "taz"}), "foo");
            CHECK_EQ("foo", sslid.value());
            sslid.value = "bar";
            CHECK_EQ("bar", sslid.value());
        }

        TEST_CASE("range_slider")
        {
            selection_rangeslider range_sslid(std::vector<std::string>({"foo", "bar", "baz", "taz"}));
            CHECK_EQ(std::vector<std::string>{}, range_sslid.value());
            range_sslid.value = std::vector<std::string>({"foo", "bar"});
            CHECK_EQ(std::vector<std::string>({"foo", "bar"}), range_sslid.value());
        }

        TEST_CASE("valid")
        {
            valid v;
            v.readout = "readout";
            CHECK_EQ("readout", v.readout());
        }
    }
}
