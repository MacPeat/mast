<sub>[Mast](README.md) / [Docs](README.md#docs) / Clean-room rules</sub>

# Clean-room rules

Mast's core has no code that derives from Wine, ReactOS, Microsoft or any other implementation of Windows. These
rules make that statement one that can be defended. They bind everyone who writes core code, and every tool.

**Work on Wine, Proton or ReactOS doesn't shut anyone out.** It decides which parts of Windows you don't write here.

| At a glance | |
| --- | --- |
| **Who** | Everyone who writes core code, people and language models alike |
| **If you worked on Wine** | You say on what, and write no Windows functions of the same part. The rest is open to you |
| **May use** | Microsoft's public documentation, public standards, and what programs do when they run |
| **May not use** | Wine, ReactOS, Microsoft's source or its disassembled programs, or anything made from them |
| **What is kept** | A row in [PROVENANCE.md](PROVENANCE.md) for every function, attestations, and scans |
| **Still to come** | The review by a person and the scan, when the project is finished |

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="assets/docs/cleanroom-fence-dark.svg">
  <img src="assets/docs/cleanroom-fence-light.svg" width="100%" alt="Two kinds of work with a fence between them. Windows' functions, in runtime, signatures and bridges: whoever writes them signs, and names the parts of Wine or ReactOS that they worked on, which others write here. Everything else, which is open to everyone: the translator, the Mac's side, the app, tests, docs, tools and the graphics engines. The same sources are permitted on both sides. Below: what may be used, such as Microsoft's public pages and standards, and what may not, such as Wine, ReactOS, Microsoft's source and the text of the SDK's headers.">
</picture>

**On this page:** [Who may write what](#who-may-write-what) · [Sources](#sources) · [How the work is done](#how-the-work-is-done) · [The attestation](#the-attestation)

## Who may write what

| Part | Open to | To sign |
| --- | --- | --- |
| **Windows' functions**: `runtime/`, `signatures/`, `bridges/` | Everyone, but for the parts that they worked on in Wine, Proton, CrossOver, ReactOS or a project based on them | [The attestation](#the-attestation), once, and kept up to date |
| **The translator and the Mac's side**: `cpu/`, `host/` | Everyone | Nothing |
| **All else**: the app, tests, docs, tools, the graphics engines | Everyone | Nothing |

- **The sources below are the same for everyone**, in `cpu/` and `host/` too. Nothing is copied or rewritten from Wine, its Mac driver included.
- **What a change does counts, not its folder.** If a change in `cpu/` or `host/` has to do what Windows does, such as fill one of its
  structures, that piece follows the first row.
- **"Worked on"** means that you wrote or reviewed code of that part, or read its source.
- **A part** is a DLL or a subject, whichever is larger: sockets, the registry, the loader, DirectInput. If you aren't sure, ask in the issue
  before you write.
- **Later work on Wine** doesn't take back what you wrote here. Add it to your attestation before your next change. From then on others write
  that part here, also where the code was yours.
- **Whoever has read Microsoft's unpublished source** writes nothing of the first row.

### Helping with a part that you know from Wine

You can still move it forward, and someone else writes the code:

- A test program that shows what goes wrong, and what the same program does on Windows.
- A description of what Windows does, from Microsoft's public pages, which you name, or from running programs on Windows.
- Reports, logs, and trying the change when it is there.

Leave out what you know only from the source: how Wine does it, its names, its structure and its comments. Whoever writes the code
asks about what Windows does, never about how Wine does it.

## Sources

### What core API code may come from

- Microsoft's public documentation, and its published open specifications of formats and protocols.
- Public standards: the PE format, RFCs, ECMA and ISO standards, Unicode's data files, and Arm's and Intel's
  architecture manuals.
- What Mast's own test programs show of Windows from outside, if a Windows PC becomes available.
- Published tables of system service numbers, as facts, with the table cited.
- Microsoft's published metadata of the Windows Runtime, the `.winmd` files of its NuGet package Microsoft.Windows.SDK.Contracts:
  the names, identifiers, order and types of interfaces and the values of enumerations alone, which are facts and no code. The owner allowed it
  on 24 December 2026. The files are neither in the repository nor in the package.
- The same of Microsoft's published metadata of the older interfaces, the `.winmd` files of its NuGet package
  Microsoft.Windows.SDK.Win32Metadata, on the same terms: names, identifiers, order and types, and values of enumerations. Microsoft's pages
  list an interface's methods by the alphabet, and programs call them by their place. The owner allowed it on 26 December 2026.
  What the methods do is written from the pages.
- The first eight bytes of ntdll's KiUserExceptionDispatcher, `cld` and a load of a function's address relative to the instruction, as
  a fact for interoperability: Overwatch's loader reads them and ends if they differ. That it reads them was seen by watching the
  loader's reads of Mast's own ntdll; what it wants there was known before to the language model that wrote it, from public descriptions
  of Windows, which themselves come from its machine code. The owner let this one form in on 24 December 2026. What follows it
  is Mast's own.
- The identifiers of the interfaces for spatial sound (`ISpatialAudioClient` and those that it leads to, in `bridges/audio/wasapi.hpp`) and
  the type library's of UI Automation: numbers that programs ask for, which Microsoft's pages don't print. The language model that wrote them
  knew them before. The interfaces' methods are from Microsoft's pages.
- What other programs do when they run, without decompiling them beyond what the law on interoperability permits
  where the developer is.

### What it may not come from

- Wine, Proton, CrossOver, ReactOS and what derives from them, as source or decompiled.
- Microsoft's source, leaked or licensed, and disassembly of its programs.
- The text of Microsoft's SDK headers. Mast's headers are written from the documentation.
- Answers, patches and snippets that come from any of these.

## How the work is done

1. **A fence for each part.** Nobody writes a Windows function here in a part that they worked on in Wine, ReactOS or a project
   based on them. Its authors attest that, and name such work, with the text below. The graphics engines' code faces Wine: whoever
   works on that and wants to write Windows' functions too names it as well. Each pull request says again that it comes from
   the permitted sources.
2. **Provenance.** Every exported function has a row in [PROVENANCE.md](PROVENANCE.md): the pages it was written
   from, and the tests that check it. A change without its row is not merged.
3. **Facts, not expression.** Numbers of system services, layouts, error codes and behaviour are facts, and may
   be recorded. The code is always Mast's own.
4. **Machines.** A language model may have learned from what is forbidden here. What it writes is not trusted: a
   person reviews it against the documentation, and it is scanned like the rest.
5. **Scans.** Someone who writes none of Windows' functions compares each change with Wine and ReactOS by a tool, and reports
   that there is a match, never the source. What matches is written anew from the documentation.
6. **Bridges are apart.** They are in repositories and libraries of their own, with their own licences. Core code
   includes no header of a bridge but `mbi.h`, which is Mast's.
7. **Records.** Attestations, provenance and scans are kept as long as the project lives.

The compiler, the proof checker and the processor model are no Windows code. Their rule is only that whatever is
taken from elsewhere keeps its licence and its notices.

> [!IMPORTANT]
> The owner decided on 20 December 2026 that the reviews and scans of rules 4 and 5 happen when the project is finished.
> Until then PROVENANCE.md lists what waits for them.

## The attestation

Whoever writes Windows' functions adds a signed file to `attestations/`, once, with this text:

> I have read CLEANROOM.md. I have not read the source of Wine, Proton, CrossOver, ReactOS or a project based on them, or
> Microsoft's unpublished source, for what I write here. Everything I submit comes from the permitted sources, and I name
> them in PROVENANCE.md.
>
> I have worked on these parts of such projects, and write no Windows functions of the same parts here: *none, or a list with
> the project, the part and the year*.
>
> I add to this list before I send a change that comes after such work.

Files that were signed with the text before 28 December 2026 stay good: they say that there was no such work. If that changes, sign this one.

---

← [Differences from Windows](docs/deviations.md) · [Docs](README.md#docs) · Next: [Provenance](PROVENANCE.md) →
