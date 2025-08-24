#include <stdio.h>
#include <string.h>
#include <glew.h>
#include <glfw3.h>
#include <cstdlib>  
#include <ctime>    
//Dimensiones de la ventana
const int WIDTH = 800, HEIGHT = 800;
GLuint letterLVAO, letterLVBO, letterMVAO, letterMVBO, letterCVAO, letterCVBO, shader;

//LENGUAJE DE SHADER (SOMBRAS) GLSL
//Vertex Shader
//recibir color, salida Vcolor
static const char* vShader = " \n\
#version 330 \n\
layout (location =0) in vec3 pos; \n\
void main() \n\
{ \n\
gl_Position=vec4(pos.x,pos.y,pos.z,1.0f); \n\
}";

//Fragment Shader
//recibir Vcolor y dar de salida color
static const char* fShader = " \n\
#version 330 \n\
out vec4 color; \n\
void main() \n\
{ \n\
color = vec4(0.5f,0.0f,0.5f,1.0f); \n\
}";

void CrearLetraL()
{
	// Letra L hecha con 4 triángulos - VERSIÓN MÁS PEQUEÑA
	// Parte vertical: 2 triángulos, Parte horizontal: 2 triángulos
	GLfloat vertices[] = {
		// PARTE VERTICAL - Lado izquierdo de la L
		// Triángulo 1 (parte superior de la vertical)
		-0.8f,  0.4f, 0.0f,  // Arriba-izquierda
		-0.8f, -0.2f, 0.0f,  // Medio-izquierda  
		-0.65f, 0.4f, 0.0f,  // Arriba-derecha

		// Triángulo 2 (parte inferior de la vertical)
		-0.8f, -0.2f, 0.0f,  // Medio-izquierda
		-0.65f,-0.2f, 0.0f,  // Medio-derecha
		-0.65f, 0.4f, 0.0f,  // Arriba-derecha

		// PARTE HORIZONTAL - Parte inferior de la L
		// Triángulo 3 (parte izquierda de la horizontal)
		-0.8f, -0.2f, 0.0f,  // Izquierda-arriba
		-0.8f, -0.35f,0.0f,  // Izquierda-abajo
		-0.5f, -0.2f, 0.0f,  // Derecha-arriba

		// Triángulo 4 (parte derecha de la horizontal)
		-0.8f, -0.35f,0.0f,  // Izquierda-abajo
		-0.5f, -0.35f,0.0f,  // Derecha-abajo
		-0.5f, -0.2f, 0.0f   // Derecha-arriba
	};

	glGenVertexArrays(1, &letterLVAO);
	glBindVertexArray(letterLVAO);

	glGenBuffers(1, &letterLVBO);
	glBindBuffer(GL_ARRAY_BUFFER, letterLVBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(GL_FLOAT), (GLvoid*)0);
	glEnableVertexAttribArray(0);

	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);
}

void CrearLetraM()
{
	// Letra M hecha con 8 triángulos - MOVIDA AL CENTRO
	// Trazo vertical izquierdo: 2 triángulos
	// Trazo vertical derecho: 2 triángulos  
	// Forma central en V: 4 triángulos (V más gruesa)
	GLfloat vertices[] = {
		// TRAZO VERTICAL IZQUIERDO (movido al centro)
		// Triángulo 1 (parte superior del trazo izquierdo)
		-0.3f,  0.4f, 0.0f,   // Arriba-izquierda
		-0.3f, -0.35f, 0.0f,  // Abajo-izquierda
		-0.15f, 0.4f, 0.0f,   // Arriba-derecha

		// Triángulo 2 (parte inferior del trazo izquierdo)
		-0.3f, -0.35f, 0.0f,  // Abajo-izquierda
		-0.15f,-0.35f, 0.0f,  // Abajo-derecha
		-0.15f, 0.4f, 0.0f,   // Arriba-derecha

		// TRAZO VERTICAL DERECHO (movido al centro)
		// Triángulo 3 (parte superior del trazo derecho)
		0.15f, 0.4f, 0.0f,    // Arriba-izquierda
		0.15f,-0.35f, 0.0f,   // Abajo-izquierda
		0.3f,  0.4f, 0.0f,    // Arriba-derecha

		// Triángulo 4 (parte inferior del trazo derecho)
		0.15f,-0.35f, 0.0f,   // Abajo-izquierda
		0.3f, -0.35f, 0.0f,   // Abajo-derecha
		0.3f,  0.4f, 0.0f,    // Arriba-derecha

		// FORMA CENTRAL EN V - Diagonal izquierda (movida al centro)
		// Triángulo 5 (parte izquierda de la V central)
		-0.20f, 0.4f, 0.0f,   // Arriba-izquierda
		0.05f,  0.0f, 0.0f,    // Abajo-centro
		-0.10f, 0.4f, 0.0f,   // Arriba-derecha

		// FORMA CENTRAL EN V - Diagonal derecha (movida al centro)
		// Triángulo 6 (parte derecha de la V central)
		-0.05f,  0.0f, 0.0f,    // Abajo-centro
		0.10f, 0.4f, 0.0f,    // Arriba-izquierda
		0.20f, 0.4f, 0.0f,    // Arriba-derecha

		// FORMA CENTRAL EN V - Diagonal izquierda (parte más gruesa, movida al centro)
		// Triángulo 7 (parte izquierda de la V central)
		-0.05f, 0.0f, 0.0f,     // Arriba-izquierda
		0.20f,  0.4f, 0.0f,   // Abajo-centro
		0.05f, 0.0f, 0.0f,     // Arriba-derecha

		// FORMA CENTRAL EN V - Diagonal derecha (parte más gruesa, movida al centro)
		// Triángulo 8 (parte derecha de la V central)
		-0.20f,  0.4f, 0.0f,  // Abajo-centro
		-0.05f, 0.0f, 0.0f,    // Arriba-izquierda
		0.05f, 0.0f, 0.0f      // Arriba-derecha
	};

	glGenVertexArrays(1, &letterMVAO);
	glBindVertexArray(letterMVAO);

	glGenBuffers(1, &letterMVBO);
	glBindBuffer(GL_ARRAY_BUFFER, letterMVBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(GL_FLOAT), (GLvoid*)0);
	glEnableVertexAttribArray(0);

	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);
}

void CrearLetraC()
{
	// Letra C hecha con 6 triángulos
	// Arco exterior: 4 triángulos, Recorte interior: 2 triángulos (para crear la abertura)
	GLfloat vertices[] = {
		// ARCO EXTERIOR - Parte superior
		// Triángulo 1 (arriba-izquierda del C exterior)
		0.5f,  0.4f, 0.0f,    // Arriba-izquierda
		0.5f,  0.2f, 0.0f,    // Medio-izquierda
		0.8f,  0.4f, 0.0f,    // Arriba-derecha

		// Triángulo 2 (arriba-derecha del C exterior)
		0.5f,  0.2f, 0.0f,    // Medio-izquierda
		0.8f,  0.2f, 0.0f,    // Medio-derecha
		0.8f,  0.4f, 0.0f,    // Arriba-derecha

		// ARCO EXTERIOR - Parte inferior
		// Triángulo 3 (abajo-izquierda del C exterior)
		0.5f, -0.2f, 0.0f,    // Medio-izquierda
		0.5f, -0.4f, 0.0f,    // Abajo-izquierda
		0.8f, -0.2f, 0.0f,    // Medio-derecha

		// Triángulo 4 (abajo-derecha del C exterior)
		0.5f, -0.4f, 0.0f,    // Abajo-izquierda
		0.8f, -0.4f, 0.0f,    // Abajo-derecha
		0.8f, -0.2f, 0.0f,    // Medio-derecha

		// PARTE VERTICAL IZQUIERDA
		// Triángulo 5 (parte superior del lado izquierdo)
		0.5f,  0.2f, 0.0f,    // Arriba-izquierda
		0.5f, -0.2f, 0.0f,    // Abajo-izquierda
		0.65f, 0.2f, 0.0f,    // Arriba-derecha

		// Triángulo 6 (parte inferior del lado izquierdo)
		0.5f, -0.2f, 0.0f,    // Abajo-izquierda
		0.65f,-0.2f, 0.0f,    // Abajo-derecha
		0.65f, 0.2f, 0.0f     // Arriba-derecha
	};

	glGenVertexArrays(1, &letterCVAO);
	glBindVertexArray(letterCVAO);

	glGenBuffers(1, &letterCVBO);
	glBindBuffer(GL_ARRAY_BUFFER, letterCVBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(GL_FLOAT), (GLvoid*)0);
	glEnableVertexAttribArray(0);

	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);
}

void AddShader(GLuint theProgram, const char* shaderCode, GLenum shaderType) //Función para agregar los shaders a la tarjeta gráfica

//the Program recibe los datos de theShader

{
	GLuint theShader = glCreateShader(shaderType);//theShader es un shader que se crea de acuerdo al tipo de shader: vertex o fragment
	const GLchar* theCode[1];
	theCode[0] = shaderCode;//shaderCode es el texto que se le pasa a theCode
	GLint codeLength[1];
	codeLength[0] = strlen(shaderCode);//longitud del texto
	glShaderSource(theShader, 1, theCode, codeLength);//Se le asigna al shader el código
	glCompileShader(theShader);//Se comila el shader
	GLint result = 0;
	GLchar eLog[1024] = { 0 };
	//verificaciones y prevención de errores
	glGetShaderiv(theShader, GL_COMPILE_STATUS, &result);
	if (!result)
	{
		glGetProgramInfoLog(theShader, sizeof(eLog), NULL, eLog);
		printf("EL error al compilar el shader %d es: %s \n", shaderType, eLog);
		return;
	}
	glAttachShader(theProgram, theShader);//Si no hubo problemas se asigna el shader a theProgram el cual asigna el código a la tarjeta gráfica
}

void CompileShaders() {
	shader = glCreateProgram(); //se crea un programa
	if (!shader)
	{
		printf("Error creando el shader");
		return;
	}
	AddShader(shader, vShader, GL_VERTEX_SHADER);//Agregar vertex shader
	AddShader(shader, fShader, GL_FRAGMENT_SHADER);//Agregar fragment shader
	//Para terminar de linkear el programa y ver que no tengamos errores
	GLint result = 0;
	GLchar eLog[1024] = { 0 };
	glLinkProgram(shader);//se linkean los shaders a la tarjeta gráfica
	//verificaciones y prevención de errores
	glGetProgramiv(shader, GL_LINK_STATUS, &result);
	if (!result)
	{
		glGetProgramInfoLog(shader, sizeof(eLog), NULL, eLog);
		printf("EL error al linkear es: %s \n", eLog);
		return;
	}
	glValidateProgram(shader);
	glGetProgramiv(shader, GL_VALIDATE_STATUS, &result);
	if (!result)
	{
		glGetProgramInfoLog(shader, sizeof(eLog), NULL, eLog);
		printf("EL error al validar es: %s \n", eLog);
		return;
	}
}

int main()
{
	//Inicialización de GLFW
	if (!glfwInit())
	{
		printf("Falló inicializar GLFW");
		glfwTerminate();
		return 1;
	}

	//****  LAS SIGUIENTES 4 LÍNEAS SE COMENTAN EN DADO CASO DE QUE AL USUARIO NO LE FUNCIONE LA VENTANA Y PUEDA CONOCER LA VERSIÓN DE OPENGL QUE TIENE ****/

	//Asignando variables de GLFW y propiedades de ventana
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	//para solo usar el core profile de OpenGL y no tener retrocompatibilidad
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

	//CREAR VENTANA
	GLFWwindow* mainWindow = glfwCreateWindow(WIDTH, HEIGHT, "Primer ventana", NULL, NULL);

	if (!mainWindow)
	{
		printf("Fallo en crearse la ventana con GLFW");
		glfwTerminate();
		return 1;
	}
	//Obtener tamaño de Buffer
	int BufferWidth, BufferHeight;
	glfwGetFramebufferSize(mainWindow, &BufferWidth, &BufferHeight);

	//asignar el contexto
	glfwMakeContextCurrent(mainWindow);

	//permitir nuevas extensiones
	glewExperimental = GL_TRUE;

	if (glewInit() != GLEW_OK)
	{
		printf("Falló inicialización de GLEW");
		glfwDestroyWindow(mainWindow);
		glfwTerminate();
		return 1;
	}

	// Asignar valores de la ventana y coordenadas
	//Asignar Viewport
	glViewport(0, 0, BufferWidth, BufferHeight);

	//Llamada a las funciones creadas antes del main
	CrearLetraL();
	CrearLetraM();
	CrearLetraC();
	CompileShaders();
	// Inicializar semilla aleatoria
	srand(static_cast<unsigned int>(time(nullptr)));

	//Loop mientras no se cierra la ventana
	float a = 0, b = 0, c = 1;
	double lastColorChangeTime = glfwGetTime(); // Obtener tiempo inicial
	
	while (!glfwWindowShouldClose(mainWindow))
	{
		//Recibir eventos del usuario
		glfwPollEvents();

		// Verificar si ha pasado un segundo
		double currentTime = glfwGetTime();
		if (currentTime - lastColorChangeTime >= 2.0) {
			// Generar colores aleatorios entre 0.0 y 1.0
			a = static_cast<float>(rand()) / static_cast<float>(RAND_MAX);
			b = static_cast<float>(rand()) / static_cast<float>(RAND_MAX);
			c = static_cast<float>(rand()) / static_cast<float>(RAND_MAX);
			
			lastColorChangeTime = currentTime; // Reiniciar temporizador
		}

		//Limpiar la ventana
		glClearColor(a, b, c, 1.0f);

		glClear(GL_COLOR_BUFFER_BIT);
		glUseProgram(shader);

		// Dibujar letra L (4 triángulos)
		glBindVertexArray(letterLVAO);
		glDrawArrays(GL_TRIANGLES, 0, 12); // 12 vértices = 4 triángulos
		glBindVertexArray(0);

		// Dibujar letra M (8 triángulos)
		glBindVertexArray(letterMVAO);
		glDrawArrays(GL_TRIANGLES, 0, 24); // 24 vértices = 8 triángulos
		glBindVertexArray(0);

		// Dibujar letra C (6 triángulos)
		glBindVertexArray(letterCVAO);
		glDrawArrays(GL_TRIANGLES, 0, 18); // 18 vértices = 6 triángulos
		glBindVertexArray(0);

		glUseProgram(0);

		glfwSwapBuffers(mainWindow);

		//NO ESCRIBIR NINGUNA LÍNEA DESPUÉS DE glfwSwapBuffers(mainWindow);
	}

	return 0;
}