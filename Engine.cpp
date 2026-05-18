#include "Engine.h"

Clock gameClock;

Engine::Engine() 
{
	int pixelWidth = VideoMode::getDesktopMode().width / 2;
	int pixelHeight = VideoMode::getDesktopMode().height / 2;
	VideoMode vm(pixelWidth, pixelHeight);
	m_Window.create(vm, "Particles", Style::Default);
}

void Engine::input(float dtAsSeconds) {

	Event event;
	while (m_Window.pollEvent(event))
	{
		if (event.type == Event::KeyPressed)
		{
			if (event.key.code == Keyboard::Escape)
			{
				m_Window.close();
			}

		}

		if (event.type == Event::Closed)
		{
			m_Window.close();
		}


		if (event.type == Event::MouseButtonPressed)
		{
			if (event.mouseButton.button == Mouse::Left)
			{
				std::cout << "the left button was pressed" << std::endl;
				std::cout << "mouse x(pixel): " << event.mouseButton.x << std::endl;
				std::cout << "mouse y(pixel): " << event.mouseButton.y << std::endl;
				for (int i = 0; i < 6; i++)
				{
					Particle part(m_Window, rand() % 10 + 5, { event.mouseButton.x, event.mouseButton.y });

					m_particles.push_back(part);
				}

			}
		}
	}

}

void Engine::update(float dtAsSeconds) 
{
	vector<Particle>::iterator it;

	for (it = m_particles.begin(); m_particles.size() > 0 && it != m_particles.end();)
	{
		if (it->getTTL() > 0.0f)
		{
			it->update(dtAsSeconds);
			it++;
		}
		else
		{
			it = m_particles.erase(it);
		}
	}
}

void Engine::draw() {

	m_Window.clear(sf::Color::Black);

	for (Particle& particle : m_particles) 
	{
		m_Window.draw(particle);
	}

	m_Window.display();
}

void Engine::run() {

	cout << "Starting Particle unit tests..." << endl;
	Particle p(m_Window, 4, { (int)m_Window.getSize().x / 2, (int)m_Window.getSize().y / 2 });
	p.unitTests();
	cout << "Unit tests complete.  Starting engine..." << endl;

	while (m_Window.isOpen())
	{
		Time time = gameClock.restart();
		float dt = time.asSeconds();

		input(dt);

		update(dt);

		draw();
	}
}