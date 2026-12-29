# Flip Studio para Claude

Plugin de Claude Code (y Cowork en el escritorio) para editar en Flip Studio por su MCP.

## Instalar

**Lo más fácil (Flip Studio 0.39 o posterior):** en Flip Studio, **Avanzado › Acceso de agente › Conectar con Claude**.
Un botón: enciende el permiso, instala este plugin y comprueba que todo responde. Sirve igual para la versión de la
Microsoft Store y la portable. Después no hace falta abrir Flip antes: se abre solo cuando Claude lo necesita.

**A mano, desde Claude Code** (con Flip Studio de la Microsoft Store, que trae el comando `flipstudio`):

```
/plugin install flip-studio --marketplace bajoelabrigo/Flip
```

(o `/plugin marketplace add bajoelabrigo/Flip` y luego `/plugin install flip-studio@flipstudio-plugins`). La primera vez,
Flip Studio pregunta si dejas entrar a Claude.

**Con otro asistente (Cursor…):** en el mismo panel, «Otros asistentes y más opciones» copia la configuración. Las guías de
este plugin van también dentro de Flip: el asistente las lee con `how_to`.

## Qué trae

| Comando | Qué hace |
|---|---|
| `/flip-studio:reel <idea>` | Reel vertical sin cara: guion en cuatro tiempos, montaje, subtítulos, comprobaciones |
| `/flip-studio:gancho <tema>` | Cinco ganchos para los primeros 2 segundos |
| `/flip-studio:subtitulos [idioma] [estilo]` | Subtítulos automáticos con estilo de reel |
| `/flip-studio:quitar-fondo <qué>` | Recorta a la persona o el objeto |
| `/flip-studio:antes-despues <efecto>` | Antes y después con barrido |
| `/flip-studio:zonas-seguras [plataforma]` | Revisa que nada quede bajo los botones de TikTok, Reels o Shorts |
| `/flip-studio:grabar-demo <tarea>` | Graba la ventana de Flip haciendo una tarea |

Skills: `reel-flip` (el método completo) y `guia-de-estilo` (la identidad visual de tus videos).

Videos 3D dibujados por código (Flip Studio 0.38, con Edge o Chrome instalado): `escena-bloques`, `escena-tinta`,
`escena-pixel`, `escena-documental`, `escena-maniqui`, `escena-objeto`, `escena-collage` (tus fotos convertidas
en película) y `escena-cuento` (cuento en 2D; también con tus ilustraciones o tu ComfyUI). Desde la 0.39: `escena-papel`, `escena-sombras`,
`escena-mapa` y `escena-corte`. Desde la 0.40: `escena-cine-oscuro`, `escena-expediente` y `escena-papel-arrugado`, tres estilos de documental. Desde la 0.41: `escena-motion`
(motion graphics: títulos, cifras, formas que se transforman).

**Música propia** (opcional): si tienes ComfyUI abierto con el modelo ACE Music V1 Flash, `music_generate` compone una canción
nueva en tu equipo y la pone en el video.

Mientras Claude trabaja, Flip muestra qué está haciendo y un botón **Detener**.

Nada se publica ni se programa en redes sin que lo confirmes.
