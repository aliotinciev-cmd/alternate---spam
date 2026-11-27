#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>

using namespace geode::prelude;

class $modify(AltSpamLayer, GJBaseGameLayer) {
	struct Fields {
		float timer = 0.f;
		bool phase = false;     // false -> следующий клик P1, true -> P2
		bool p1Down = false;
		bool p2Down = false;
	};

	void releaseAll() {
		auto f = m_fields.self();
		if (f->p1Down) { this->releaseButton(1, true);  f->p1Down = false; }
		if (f->p2Down) { this->releaseButton(1, false); f->p2Down = false; }
	}

	void update(float dt) {
		auto f = m_fields.self();

		// только в уровне, не в редакторе
		bool run = Mod::get()->getSettingValue<bool>("enabled")
			&& PlayLayer::get() && !m_player1->m_isDead;

		if (!run) {
			f->timer = 0.f;
			releaseAll();
			GJBaseGameLayer::update(dt);
			return;
		}

		float cps = static_cast<float>(Mod::get()->getSettingValue<double>("cps"));
		float interval = 1.f / std::max(cps, 1.f);

		f->timer += dt;
		int guard = 0;
		while (f->timer >= interval && guard++ < 8) {
			f->timer -= interval;
			releaseAll();
			if (!f->phase) { this->pushButton(1, true);  f->p1Down = true; }
			else           { this->pushButton(1, false); f->p2Down = true; }
			f->phase = !f->phase;
		}

		GJBaseGameLayer::update(dt);
	}
};
