// rea decompile_all
// name: FUN_0045b454
// address: 0x45b454
// body: available
// range: 0x45b454-0x45b5e5 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0045b454(int *param_1,uint *param_2)

{
  uint uVar1;
  char cVar2;
  BYTE local_118 [256];
  int *local_18;
  uint local_14;
  undefined1 local_10;
  undefined2 local_e;
  uint local_c;
  
  if (((((*(byte *)(param_1 + 7) & 0x10) != 0) &&
       (local_18 = (int *)FUN_00471a10(param_1), local_18 != (int *)0x0)) && (local_18[0x94] != 0))
     && (cVar2 = (**(code **)(*(int *)local_18[0x94] + 0x24))((int *)local_18[0x94],param_1,param_2)
        , cVar2 != '\0')) {
    return;
  }
  if ((*param_2 < 0x100) || (0x108 < *param_2)) {
    uVar1 = *param_2;
    if ((uVar1 < 0x200) || (0x20a < uVar1)) {
      if (uVar1 == 0xb00b) {
        FUN_00459d50(param_1,0xb00b,param_2[1],param_2[2]);
      }
    }
    else {
      if (((*(byte *)(param_1 + 0x14) & 0x80) == 0) &&
         (((uVar1 == 0x203 || (uVar1 == 0x206)) || (uVar1 == 0x209)))) {
        *param_2 = *param_2 - 2;
      }
      uVar1 = *param_2;
      if (uVar1 == 0x200) {
        FUN_0047b4bc(*(undefined4 *)PTR_DAT_007870d0,param_1,param_2);
      }
      else {
        if (uVar1 != 0x201) {
          if (uVar1 == 0x202) {
            *(ushort *)(param_1 + 0x15) = *(ushort *)(param_1 + 0x15) & 0xfffe;
            goto LAB_0045b5d6;
          }
          if (uVar1 != 0x203) {
            if (((*(char *)(DAT_0078ae8c + 0x20) != '\0') && (*(int *)(DAT_0078ae8c + 0x1c) != 0))
               && (*param_2 == *(uint *)(DAT_0078ae8c + 0x1c))) {
              GetKeyboardState(local_118);
              local_14 = *param_2;
              local_10 = FUN_00471954(local_118);
              local_e = (undefined2)param_2[1];
              local_c = param_2[2];
              FUN_004045b4(param_1,&local_14);
              return;
            }
            goto LAB_0045b5d6;
          }
        }
        if (*(char *)((int)param_1 + 0x5d) == '\x01') {
          FUN_004045b4(param_1);
          return;
        }
        *(ushort *)(param_1 + 0x15) = *(ushort *)(param_1 + 0x15) | 1;
      }
    }
  }
  else {
    local_18 = (int *)FUN_00471a10(param_1);
    if ((local_18 != (int *)0x0) &&
       (cVar2 = (**(code **)(*local_18 + 0xf0))(local_18,param_1,param_2), cVar2 != '\0')) {
      return;
    }
  }
LAB_0045b5d6:
  (**(code **)(*param_1 + -0x14))(param_1,param_2);
  return;
}

