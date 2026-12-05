#include "ComplexPlane.h"
#include <complex>
#include <iomanip>
#include <cmath>
#include <sstream>
#include <iomanip>

ComplexPlane::ComplexPlane(int pixelWidth, int pixelHeight)
{
	m_pixel_size = { pixelWidth, pixelHeight };
	m_aspectRatio = double(pixelHeight) / pixelWidth;
	m_plane_center = { 0, 0 };
	m_plane_size = { BASE_WIDTH, BASE_HEIGHT * m_aspectRatio };
	m_zoomCount = 0;
	m_state = State::CALCULATING;
	m_vArray.setPrimitiveType(sf::Points);
	m_vArray.resize(pixelWidth * pixelHeight);
}

void ComplexPlane::draw(RenderTarget& target, RenderStates states) const
{
	target.draw(m_vArray);
}

void ComplexPlane::updateRender()
{
	if (m_state == State::CALCULATING)
	{
		for (int i = 0; i < m_pixel_size.y; i++)
		{
			for (int j = 0; j < m_pixel_size.x; j++)
			{
				m_vArray[j + i * m_pixel_size.x].position = { float(j), float(i) };
				Vector2f currCoord = mapPixelToCoords({ j, i }); //covert {j, i} into the values on the coordinate plane
				int numIterations = countIterations(currCoord);
				Uint8 r, g, b;
				iterationsToRGB(numIterations, r, g, b);
				m_vArray[j + i * m_pixel_size.x].color = { r, g, b };
			}
		}
		m_state = State::DISPLAYING;
	}
}

void ComplexPlane::zoomIn()
{
	m_zoomCount++;
	float x, y;

	x = BASE_WIDTH * pow(BASE_ZOOM, m_zoomCount);
	y = BASE_HEIGHT * m_aspectRatio * pow(BASE_ZOOM, m_zoomCount);

	m_plane_size = {float(x), float(y)};

	m_state = State::CALCULATING;
	
	
}
void ComplexPlane::zoomOut()
{
	m_zoomCount--;
	float x, y;

	x = BASE_WIDTH * pow(BASE_ZOOM, m_zoomCount);
	y = BASE_HEIGHT * m_aspectRatio * pow(BASE_ZOOM, m_zoomCount);

	m_plane_size = {float(x),float(y)};

	m_state = State::CALCULATING;
}

void ComplexPlane::setCenter(Vector2i mousePixel)
{
	Vector2f center = mapPixelToCoords(mousePixel);
	m_plane_center = center;
	m_state = State::CALCULATING;
}

void ComplexPlane::setMouseLocation(Vector2i mousePixel)
{
	Vector2f location = mapPixelToCoords(mousePixel);
	m_mouseLocation = location;
}

void ComplexPlane::loadText(Text& text)
{
	stringstream cc;

	cc << fixed << setprecision(4);

	cc << "Mandelbrot Set" << endl;
	cc << "Center: (" << m_plane_center.x << ", " << m_plane_center.y << ")" << endl;
	cc << "Cursor: (" << m_mouseLocation.x << ", " << m_mouseLocation.y << ")" << endl;
	cc << "Left-Click to Zoom in" << endl;
	cc << "Right-Click to Zoom out";

	text.setString(cc.str());
}

Vector2f ComplexPlane::mapPixelToCoords(Vector2i mousePixel)
{
	double horizontalPlaneDistance = double(m_plane_size.x) / 2;
	double verticalPlaneDistance = double(m_plane_size.y) / 2;

	//The general formula for mapping number n from a range [a, b] into the range [c, d]: ((n  - a) / (b - a)) * (d - c) + c
	double nx = mousePixel.x;
	double ax = 0;
	double bx = m_pixel_size.x;
	double cx = m_plane_center.x - horizontalPlaneDistance;
	double dx = m_plane_center.x + horizontalPlaneDistance;


	double ny = mousePixel.y;
	double ay = m_pixel_size.y;
	double by = 0;
	double cy = m_plane_center.y - verticalPlaneDistance;
	double dy = m_plane_center.y + verticalPlaneDistance;

	float mappedX = ((nx - ax) / (bx - ax)) * (dx - cx) + cx;
	float mappedY = ((ny - ay) / (by - ay)) * (dy - cy) + cy;
	return { float(mappedX), float(mappedY) };
}

size_t ComplexPlane::countIterations(Vector2f coord)
{
	int i = 0;
	complex<double> c = { coord.x, coord.y };
	complex<double> z = c;
	while((z.real() * z.real() + z.imag() * z.imag()) < 4.0 && i < 64)
	//while (abs(z) < 2.0 && i < 64)
	{
		z = z * z + c;
		//cout << "z_" << i << "= " << z << endl;
		//cout << "|z| = " << abs(c) << endl;
		i++;
	}
	//if (i == 64) cout << c << " converges!" << endl;
	//else cout << c << " escapes after " << i << " iterations" << endl;
	return i;
}

void ComplexPlane::iterationsToRGB(size_t count, Uint8& r, Uint8& g, Uint8& b)
{
	if (count == MAX_ITER)
	{
		r = 0;
		g = 0;
		b = 0;
	}
	else if (count >= 0 && count < MAX_ITER)
	{
		double initialH = 300;
		double changeInH = 4.6875 * count;
		double finalH = initialH - changeInH;
		r = finalH;
		g = 100;
		b = 50;
	}
}

/*

5 color regions for h in hsl:
0-75
75-150
150-225
225-300

(300)-(300-75)
(300-75)-(300-150)
(300-150)-(300-225)
(300-225)-(300-300)

map this into count:
0-16
16-32
32-48
48-64

1 count = 4.6875 h

*/
