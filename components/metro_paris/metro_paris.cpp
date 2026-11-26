#include "metro_paris.h"
#include <algorithm>
#include <cstdio>

namespace esphome::metro_paris {
using tessera::Font;
namespace ui = tessera::ui;

struct Passage { tessera::Text destination; uint32_t at = 0; };

class Board : public tessera::Tile {
 public:
  explicit Board(MetroParis *plugin) : plugin_(plugin) {}
  void create(const tessera::TileContext &c) override {
    width_ = c.width; height_ = c.height;
    count_ = c.options["count"] | 2;
    line_id_ = c.options["line"] | "";
    background_ = ui::block(c.parent, theme::CAMERA_PAGE);
    lv_obj_set_size(background_, width_, height_);
    lv_obj_set_style_radius(background_, 0, 0);
    header_ = ui::block(background_, theme::QR_LIGHT);
    lv_obj_set_pos(header_, 0, 0);
    lv_obj_set_size(header_, width_, ui::px(54));
    mark_ = ui::label(header_, Font::TITLE, theme::QR_DARK);
    lv_obj_set_pos(mark_, ui::px(6), ui::px(10));
    line_ = ui::label(header_, Font::TITLE, theme::QR_DARK);
    lv_obj_set_pos(line_, ui::px(36), ui::px(10));
    destination_ = ui::label(header_, Font::BODY_LARGE, theme::QR_DARK);
    lv_obj_set_pos(destination_, ui::px(70), ui::px(12));
    lv_obj_set_width(destination_, std::max(1, width_-ui::px(145)));
    clock_ = ui::label(header_, Font::BODY, theme::QR_DARK);
    lv_obj_set_pos(clock_, width_-ui::px(65), ui::px(14));
    status_ = ui::label(background_, Font::BODY, theme::CAMERA_INK);
    lv_obj_set_pos(status_, ui::px(8), ui::px(60));
    lv_obj_set_width(status_, width_-ui::px(16));
    for (int i=0; i<4; ++i) {
      dest_[i] = ui::label(background_, Font::BODY, theme::CAMERA_INK);
      times_[i] = ui::label(background_, Font::VALUE, theme::CALIBRATION_MARK);
    }
    stripe_ = ui::block(background_, theme::CALIBRATION_MARK);
    lv_obj_set_style_radius(stripe_, 0, 0);
    lv_obj_set_pos(stripe_, 0, height_-ui::px(5));
    lv_obj_set_size(stripe_, width_, ui::px(5));
    ui::set_text(mark_, "M");
    std::string id = roomy::plain(line_id_);
    int number = id.size() >= 2 ? atoi(id.c_str()+id.size()-2) - 70 : 0;
    ui::set_text(line_, number > 0 ? std::to_string(number) : "");
  }
  void on_state(JsonObjectConst data) override {
    passages_.clear();
    wait_ = data["wait"] | "";
    stale_ = data["stale"] | false;
    for (JsonObjectConst item : data["items"].as<JsonArrayConst>()) {
      Passage p; p.destination = item["destination"] | ""; p.at = item["at"] | 0u;
      if (p.at) passages_.push_back(std::move(p));
    }
    std::sort(passages_.begin(), passages_.end(), [](const Passage &a, const Passage &b) { return a.at < b.at; });
  }
  void on_tick(uint32_t now) override {
    ui::set_text(clock_, now ? tessera::clock_text(now) : "");
    const Passage *next[4] = {};
    int n=0;
    for (const auto &p : passages_) if (p.at + 30 >= now && n < std::min(count_,4)) next[n++]=&p;
    ui::set_text(destination_, n ? roomy::plain(next[0]->destination) : "");
    ui::set_text(status_, stale_ ? plugin_->text("old") : !wait_.empty() ? plugin_->text("waiting") : n ? "" : plugin_->text("none"));
    const int top = ui::px(82), row = std::max(1, (height_-top-ui::px(10))/2);
    for (int i=0; i<4; ++i) {
      const int col=i%2, r=i/2, x=col*width_/2;
      lv_obj_set_pos(dest_[i], x+ui::px(6), top+r*row);
      lv_obj_set_size(dest_[i], width_/2-ui::px(12), ui::line_height(Font::BODY));
      lv_obj_set_pos(times_[i], x+ui::px(6), top+r*row+ui::line_height(Font::BODY));
      lv_obj_set_size(times_[i], width_/2-ui::px(12), std::max(1,row-ui::line_height(Font::BODY)));
      ui::set_text(dest_[i], next[i] ? roomy::plain(next[i]->destination) : "");
      ui::set_text(times_[i], next[i] && now ? std::to_string(next[i]->at <= now ? 0 : (next[i]->at-now)/60) : "");
    }
  }
 private:
  MetroParis *plugin_;
  int width_=0, height_=0, count_=2;
  bool stale_=false;
  tessera::Text line_id_, wait_;
  tessera::List<Passage> passages_;
  lv_obj_t *background_{}, *header_{}, *mark_{}, *line_{}, *destination_{}, *clock_{}, *status_{}, *stripe_{};
  lv_obj_t *dest_[4]{}, *times_[4]{};
};

void MetroParis::setup() { add_tile("departures", [this]() { return new Board(this); }); }
}  // namespace esphome::metro_paris
