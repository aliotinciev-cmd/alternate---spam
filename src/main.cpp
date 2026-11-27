#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>

using namespace geode::prelude;

static bool g_injecting = false;

class $modify(AltSpamLayer, GJBaseGameLayer) {
	struct Fields {
		float timer = 0.f;
		bool phase = false;
		bool held = false;
		bool p1Down = false;
		bool p2Down = false;
	};

	void handleButton(bool down, int button, bool isPlayer1) {
		if (!g_injecting && button == 1) {
			m_fields->held = down;
		}
		GJBaseGameLayer::handleButton(down, button, isPlayer1);
	}

	void injectPush(bool p1) {
		g_injecting = true;
		this->pushButton(1, p1);
		g_injecting = false;
		(p1 ? m_fields->p1Down : m_fields->p2Down) = true;
	}

	void releaseAll() {
		auto f = m_fields.self();
		g_injecting = true;
		if (f->p1Down) { this->releaseButton(1, true);  f->p1Down = false; }
		if (f->p2Down) { this->releaseButton(1, false); f->p2Down = false
