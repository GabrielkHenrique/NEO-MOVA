"""Atualiza a lista dos arquivos de evidência publicados no GitHub.

Execute na raiz do projeto: python3 scripts/gerar-inventario-evidencias.py
O Git ignora backups de flash e saídas de build; eles não entram no inventário.
"""

from pathlib import Path
import subprocess

RAIZ = Path(__file__).resolve().parents[1]
EVIDENCIAS = RAIZ / "docs/evidencias"
SAIDA = EVIDENCIAS / "INVENTARIO.md"


def descricao(caminho: Path) -> str:
    nome = caminho.name.lower()
    if nome in {"manifesto.md", "superado.md"}:
        return "Contexto e limites do ensaio"
    if nome.endswith("verificacao-http.json"):
        return "Respostas de requisições HTTP"
    if nome.endswith("verificacao-real.json"):
        return "Status e comandos da placa via USB"
    if nome == "resultado.json":
        return "Resultado de teste de navegador"
    if caminho.suffix == ".png":
        return "Captura de tela; conferir origem no índice"
    if caminho.suffix == ".log":
        return "Log técnico"
    if caminho.suffix == ".json":
        return "Dados estruturados do ensaio"
    if caminho.suffix in {".html", ".h", ".ino", ".cpp", ".py"}:
        return "Cópia de página, fonte ou script do ensaio"
    if caminho.suffix == ".ogg":
        return "Áudio recebido no ensaio"
    return "Artefato do ensaio"


resultado = subprocess.run(
    ["git", "ls-files", "--cached", "--others", "--exclude-standard", "-z", "docs/evidencias"],
    cwd=RAIZ,
    check=True,
    capture_output=True,
)
arquivos = sorted(
    RAIZ / nome.decode() for nome in resultado.stdout.split(b"\0") if nome
)
arquivos = [p for p in arquivos if p.is_file() and p != SAIDA]

linhas = [
    "# Inventário dos arquivos de evidência publicados",
    "",
    "Gerado por `python3 scripts/gerar-inventario-evidencias.py`. "
    "A coluna de finalidade descreve o formato; as conclusões e os limites "
    "estão no [dossiê](README.md) e nos manifestos de cada data.",
    "",
    f"Total: **{len(arquivos)} arquivos**. Os backups de flash e builds locais ignorados pelo Git não constam aqui.",
    "",
]
grupo_anterior = None
for indice, arquivo in enumerate(arquivos):
    grupo = arquivo.parent.relative_to(EVIDENCIAS).parts[0] if arquivo.parent != EVIDENCIAS else "raiz"
    if grupo != grupo_anterior:
        linhas += [f"## {grupo}", "", "| Arquivo | Finalidade | Tamanho |", "|---|---|---:|"]
        grupo_anterior = grupo
    relativo = arquivo.relative_to(EVIDENCIAS).as_posix()
    tamanho = f"{arquivo.stat().st_size / 1024:.1f} KiB"
    linhas.append(f"| [{relativo}]({relativo}) | {descricao(arquivo)} | {tamanho} |")
    proximo = arquivos[indice + 1] if indice + 1 < len(arquivos) else None
    proximo_grupo = (proximo.parent.relative_to(EVIDENCIAS).parts[0]
                     if proximo and proximo.parent != EVIDENCIAS else "raiz")
    if proximo is None or proximo_grupo != grupo:
        linhas.append("")

SAIDA.write_text("\n".join(linhas) + "\n", encoding="utf-8")
print(f"{SAIDA}: {len(arquivos)} arquivos")
