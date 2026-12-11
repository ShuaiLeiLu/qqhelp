// rea decompile_all
// name: FUN_00603d74
// address: 0x603d74
// body: available
// range: 0x603d74-0x603fac inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00603d74(int param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  int local_c;
  
  local_c = 0;
  if (*(int *)(param_1 + 0x7c) < 1) {
    uVar2 = param_3 + 5;
    uVar3 = uVar2;
  }
  else {
    if (*(char *)(param_1 + 0x1c) == '\x02') {
      FUN_00604500(param_1);
    }
    FUN_00602d00(param_1,param_1 + 0xb10);
    FUN_00602d00(param_1,param_1 + 0xb1c);
    local_c = FUN_0060369c(param_1);
    uVar2 = *(int *)(param_1 + 0x16a0) + 10U >> 3;
    uVar3 = *(int *)(param_1 + 0x16a4) + 10U >> 3;
    if (uVar3 <= uVar2) {
      uVar2 = uVar3;
    }
  }
  if ((uVar2 < param_3 + 4U) || (param_2 == 0)) {
    if (uVar2 == uVar3) {
      if (*(int *)(param_1 + 0x16b4) < 0xe) {
        *(ushort *)(param_1 + 0x16b0) =
             *(ushort *)(param_1 + 0x16b0) |
             (short)param_4 + 2 << ((byte)*(undefined4 *)(param_1 + 0x16b4) & 0x1f);
        *(int *)(param_1 + 0x16b4) = *(int *)(param_1 + 0x16b4) + 3;
      }
      else {
        *(ushort *)(param_1 + 0x16b0) =
             *(ushort *)(param_1 + 0x16b0) |
             (short)(param_4 + 2U) << ((byte)*(undefined4 *)(param_1 + 0x16b4) & 0x1f);
        iVar1 = *(int *)(param_1 + 0x14);
        *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) + 1;
        *(undefined1 *)(*(int *)(param_1 + 8) + iVar1) = *(undefined1 *)(param_1 + 0x16b0);
        iVar1 = *(int *)(param_1 + 0x14);
        *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) + 1;
        *(char *)(*(int *)(param_1 + 8) + iVar1) =
             (char)((ushort)*(undefined2 *)(param_1 + 0x16b0) >> 8);
        *(short *)(param_1 + 0x16b0) =
             (short)((int)(param_4 + 2U & 0xffff) >>
                    (0x10U - (char)*(undefined4 *)(param_1 + 0x16b4) & 0x1f));
        *(int *)(param_1 + 0x16b4) = *(int *)(param_1 + 0x16b4) + -0xd;
      }
      FUN_0060403c(param_1,&DAT_007834b0,&DAT_00783930);
    }
    else {
      if (*(int *)(param_1 + 0x16b4) < 0xe) {
        *(ushort *)(param_1 + 0x16b0) =
             *(ushort *)(param_1 + 0x16b0) |
             (short)param_4 + 4 << ((byte)*(undefined4 *)(param_1 + 0x16b4) & 0x1f);
        *(int *)(param_1 + 0x16b4) = *(int *)(param_1 + 0x16b4) + 3;
      }
      else {
        *(ushort *)(param_1 + 0x16b0) =
             *(ushort *)(param_1 + 0x16b0) |
             (short)(param_4 + 4U) << ((byte)*(undefined4 *)(param_1 + 0x16b4) & 0x1f);
        iVar1 = *(int *)(param_1 + 0x14);
        *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) + 1;
        *(undefined1 *)(*(int *)(param_1 + 8) + iVar1) = *(undefined1 *)(param_1 + 0x16b0);
        iVar1 = *(int *)(param_1 + 0x14);
        *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) + 1;
        *(char *)(*(int *)(param_1 + 8) + iVar1) =
             (char)((ushort)*(undefined2 *)(param_1 + 0x16b0) >> 8);
        *(short *)(param_1 + 0x16b0) =
             (short)((int)(param_4 + 4U & 0xffff) >>
                    (0x10U - (char)*(undefined4 *)(param_1 + 0x16b4) & 0x1f));
        *(int *)(param_1 + 0x16b4) = *(int *)(param_1 + 0x16b4) + -0xd;
      }
      FUN_00603700(param_1,*(int *)(param_1 + 0xb14) + 1,*(int *)(param_1 + 0xb20) + 1,local_c + 1);
      FUN_0060403c(param_1,param_1 + 0x8c,param_1 + 0x980);
    }
  }
  else {
    FUN_006039f8(param_1,param_2,param_3,param_4);
  }
  FUN_00602930(param_1);
  if (param_4 != 0) {
    FUN_00604600(param_1);
  }
  return;
}

