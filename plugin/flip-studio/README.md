# Flip Studio para Claude

Plugin de Claude Code (y Cowork en el escritorio) para editar en Flip Studio por su MCP.

## Instalar

1. Instala Flip Studio desde la Microsoft Store (trae el comando `flipstudio`). Si usas la
   versión portable, pon su carpeta en el PATH.
2. En Flip Studio: **Ajustes › Acceso de agente** encendido.
3. En Claude Code:

```
/plugin install flip-studio --marketplace bajoelabrigo/Flip
```

(o `/plugin marketplace add bajoelabrigo/Flip` y luego `/plugin install flip-studio@flipstudio-plugins`).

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
en película) y `escena-cuento` (cuento en 2D; también con tus ilustraciones o tu ComfyUI).

Nada se publica ni se programa en redes sin que lo confirmes.
