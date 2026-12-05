#include "ComplexPlane.h"
#include <filesystem>

int main()
{
	int pixelWidth = VideoMode::getDesktopMode().width / 2;
	int pixelHeight = VideoMode::getDesktopMode().height / 2;

	VideoMode vm(pixelWidth, pixelHeight);
	RenderWindow window(vm, "Mandelbrot Set", Style::Default);

	ComplexPlane plane(pixelWidth, pixelHeight);


	 //Load the font
	Font font;
	font.loadFromFile("fonts/arialbd.ttf");

    cout << "Working dir: " << filesystem::current_path() << endl;

	Text text;
	text.setFont(font);
	text.setString("Mandelbrot Set");
	text.setCharacterSize(22);
	text.setFillColor(Color::White);

    bool update = true; //update initially, then only when they click the mouse


    //frame loop
    while (window.isOpen())
    {
        //input
        if (Keyboard::isKeyPressed(Keyboard::Escape))
        {
            window.close();
        }

        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed) window.close();
            if (event.type == sf::Event::MouseButtonPressed)
            {
                if (event.mouseButton.button == sf::Mouse::Right)
                {
                    plane.zoomOut();
                    plane.setCenter({ event.mouseButton.x, event.mouseButton.y });
					update = true;
                }
                else if (event.mouseButton.button == sf::Mouse::Left)
                {
                    plane.zoomIn();
                    plane.setCenter({ event.mouseButton.x, event.mouseButton.y });
                    cout << "Mouse button pressed" << endl;
                    cout << "x: " << event.mouseButton.x << endl;
                    cout << "y: " << event.mouseButton.y << endl;

                    update = true; //Tell rainbow screen to recalculate the VertexArray
                }
            }
            if(event.type == sf::Event::MouseMoved)
            {
                plane.setMouseLocation({ event.mouseButton.x, event.mouseButton.y });
            }
        }

        //update
        if (update)
        {
            plane.updateRender();
            //plane.loadText();
            update = false;
        }
		plane.loadText(text);

        //draw
        window.clear();
        window.draw(plane);
        window.draw(text);
        window.display();
    }
}
