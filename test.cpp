//#include <SFML/Graphics.hpp>
//
//#include <iostream>
//using namespace sf;
//using namespace std;
//
//class RainbowScreen : public Drawable
//{
//    public:
//        RainbowScreen(int pixelWidth, int pixelHeight);
//        void draw(RenderTarget& target, RenderStates states) const override;
//        void update();
//    private:
//        VertexArray m_va;
//        Vector2i pixel_size;
//};
//
//void RainbowScreen::update()
//{
//    int pixelHeight = pixel_size.y;
//    int pixelWidth = pixel_size.x;
//
//    for (int i = 0; i < pixelHeight; i++)
//    {
//        Uint8 r, g, b;
//        r = rand() % 256;
//        g = rand() % 256;
//        b = rand() % 256;
//        for (int j = 0; j < pixelWidth; j++)
//        {
//            m_va[i * pixelHeight + j].position = { (float)j, (float)i };
//            m_va[i * pixelHeight + j].color = { r, g, b };
//        }
//    }
//}
//
//RainbowScreen::RainbowScreen(int pixelWidth, int pixelHeight)
//{
//    pixel_size = { pixelWidth, pixelHeight };
//    m_va.setPrimitiveType(Points);
//    m_va.resize(pixelWidth * pixelHeight);
//}
//    
//
//void RainbowScreen::draw(RenderTarget& target, RenderStates states) const
//{
//    target.draw(m_va);
//}
//
//
//int main()
//{
//    int pixelWidth = VideoMode::getDesktopMode().width;
//    int pixelHeight = VideoMode::getDesktopMode().height;
//    VideoMode vm(pixelWidth, pixelHeight);
//    RenderWindow window(vm, "Rainvow Screen", Style::Default);
//
//    RainbowScreen rain(pixelWidth, pixelHeight);
//
//    bool update = true; //update initially, then only when they click the mouse
//
//
//    //frame loop
//    while (window.isOpen())
//    {
//        //input
//        if (Keyboard::isKeyPressed(Keyboard::Escape))
//        {
//            window.close();
//        }
//
//        Event event;
//        while (window.pollEvent(event))
//        {
//            if (event.type == sf::Event::Closed) window.close();
//            if (event.type == sf::Event::MouseButtonPressed)
//            {
//                if (event.mouseButton.button == sf::Mouse::Left)
//                {
//                    cout << "Mouse button pressed" << endl;
//                    cout << "x: " << event.mouseButton.x << endl;
//                    cout << "y: " << event.mouseButton.y << endl;
//
//                    update = true; //Tell rainbow screen to recalculate the VertexArray
//                }
//            }
//        }
//
//        //update
//        if (update)
//        {
//            rain.update();
//            update = false;
//        }
//
//        //draw
//        window.clear();
//        window.draw(rain);
//        window.display();
//    }
//}