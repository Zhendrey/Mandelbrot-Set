#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>

const unsigned int MAX_ITER = 64;
const float BASE_WIDTH = 4.0;
const float BASE_HEIGHT = 4.0;
const float BASE_ZOOM = 0.5;

enum State {CALCULATING, DISPLAYING};

class ComplexPlane : public sf::Drawable
{
	public:
		ComplexPlane(int pixelWidth, int pixelHeight);
		void draw(RenderTarget& target, RenderStates states) const;
		void zoomIn();
		void zoomOut();
		void setCenter(Vector2i mousePixel);
		void setMouseLocation(Vector2i mousePixel);
		void loadText(Text& text);
		void updateRender();


	private:
		sf::VertexArray m_vArray;
		State m_state;
		sf::Vector2f m_mouseLocation;
		sf::Vector2i m_pixel_size;
		sf::Vector2f m_plane_center;
		sf::Vector2f m_plane_size;
		int m_zoomCount;
		float m_aspectRatio;
		int countIterations(Vector2f coord);
		void iterationsToRGB(size_t count, sf::Uint8& r, sf::Uint8& g, sf::Uint8& b);
		Vector2f mapPixelToCoords(Vector2i mousePixel);
};