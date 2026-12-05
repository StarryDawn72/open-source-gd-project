# cat
from pathlib import Path

start_string = """
<p align="center">
  <img src="banner.png" alt="Logo">
</p>

<h1 align="center">Manually verified reconstructions of Geometry Dash functions for modders</h1>

Welcome to the Open Source Geometry Dash Project. This is (hopefully) what I plan to be the most reliable source of information for reverse-engineered function implementations. Basically, I like wasting hours of my spare time and making myself suffer just so I can help the GD modding community.

## Verified for accuracy

Complex functions are verified by overriding the original and testing the behavior in-game.

*Note: if you see member variables that don't exist in the Geode bindings, that's because some of were renamed. A list of them can be found in [the markdown file](./RENAMED_BINDINGS.md)*.

## Information

- Game versions: 2.2081, 2.2091
- Software used for reversing: [Hex-Rays IDA Professional 9.5](https://hex-rays.com/ida-pro) with [BromaIDA for symbols](https://github.com/Stazzical/BromaIDA)

## Contribution (please read)

If you are in need of a function's code that isn't already on this list, or want to simply request an addition, please open a PR or message me on discord at @starrydawn72. All pull requests will go through manual confirmation before being added to the repository.
<br>
<br>
**Rules for submitting a function** through a pull request:
- Decompilation must be done in IDA, reconstructions using Ghidra will not be accepted
- Its behavior must be tested in-game by overriding the original using a Geode mod
- Member variables featured in [RENAMED_BINDINGS.md](./RENAMED_BINDINGS.md) must use their new name
- The function's opening brace should be on the next line (for consistency)
- Always prefer C-style casts over static_cast to match RobTop's coding style (e.g. `(RingObject*)m_touchingRings->objectAtIndex(i)`)

You should view the existing reconstructions on this repo to get an idea of the style before submission.

## Functions

"""

ROOT_DIR = Path(__file__).resolve().parent
VERSIONS_DIR = ROOT_DIR / "versions"
README_PATH = ROOT_DIR / "README.md"

HTML_START = "<details>\n"
HTML_END = "</details>\n"
SUMMARY_START = "\t<summary> <b>"
SUMMARY_MID = "</b>  ("
SUMMARY_END = ")</summary>\n"
UL_START = "\t<ul>\n"
UL_END = "\t</ul>\n"
LI_START = "\t\t<li><a href=\"./versions/"
LI_MID = '">'
LI_END = "</a></li>\n"
LI_SLASH = "/"

FINISHED_CLASSES = {
    "2.2081": {
        "AnimatedShopKeeper",
        "CCCircleWaveDelegate",
        "CCCircleWave",
        "GJFlyGroundLayer",
        "GJGroundLayer"
    },
    "2.2091": {
        "PlayerFireBoostSprite",
        "CCCircleWave",
        "CCCircleWaveDelegate",
        "GJFlyGroundLayer",
        "GravityEffectSprite",
        "CCLightning",
        "GJGroundLayer"
    }
}

functions_in_version = 0

def get_others_string(version):
    return f"""<details>
        <summary> <b>Other</b> (1)</summary>
        <ul>
            <li><a href="./versions/{version}/CustomFunctions.h">CustomFunctions</a></li>
        </ul>
    </details>
    """

def is_function_def(line: str, next_line: str):

    hugs_start = line == line.lstrip()
    if not hugs_start: return False

    has_parens = "(" in line and ")" in line
    if not has_parens: return False

    has_opening_brace = "{" in line or next_line == next_line.lstrip() and "{" in next_line
    if not has_opening_brace: return False

    return True

def parse_func_name(line: str):
    left = line.split("(")[0]

    if "::" in left:
        return left.split("::")[-1]
    else:
        left = " ".join(left.split()) 
        return left.split(" ")[-1]

# def parse_class_name(line: str):
#     # cocos2d::CCRect cocos2d::CCLightning::someFunc(...) {}

#     if "::" not in line: return ""

#     left = line.split("(")[0]


def get_entry_string(directory, version):
    directory = Path(directory)
    if not directory.exists() or not directory.is_dir():
        raise Exception("Directory failure")

    global functions_in_version
    functions_in_version = 0

    result = []

    for class_file in sorted(directory.iterdir()):
        if not class_file.is_file() or class_file.suffix.lower() != ".cpp": continue
        
        raw = class_file.read_text("utf-8")
        raw_lines = raw.split("\n")
        line_count = len(raw_lines)

        complete_string = " ✔️" if (class_file.stem in FINISHED_CLASSES[version]) else ""
        func_count = 0
        li_strings = ""

        for i in range(line_count - 1):
            line = raw_lines[i]
            next_line = raw_lines[i + 1]

            if not is_function_def(line, next_line): continue

            func_count += 1
            name: str = parse_func_name(line)

            current_li = LI_START + version + "/" + class_file.name + "#L" + str(i + 1) + LI_MID + name + LI_END
            li_strings += current_li

        entry = HTML_START + SUMMARY_START + class_file.stem + complete_string + SUMMARY_MID + f"{func_count}" + SUMMARY_END + UL_START
        entry += li_strings + UL_END + HTML_END

        result.append(entry)
        functions_in_version += func_count

    if not result:
        raise Exception("Result was null")

    return ''.join(result) + get_others_string(version)

def update():
    version_entries = []

    for item in sorted(VERSIONS_DIR.iterdir()):
        if item.is_dir():
            version_entries.append("### " + item.name + "\n\n" + get_entry_string(item, item.name) + "\n")
            # version_entries.append("### " + item.name + f" ({functions_in_version})\n\n" + get_entry_string(item, item.name) + "\n")

    version_entries.reverse() # latest version first

    with README_PATH.open("w", encoding="utf-8") as file:
        file.write(start_string + "".join(version_entries))

    print(f"updated {README_PATH}")

if __name__ == "__main__":
    update()