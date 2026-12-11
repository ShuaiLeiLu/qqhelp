// rea decompile_all
// name: FUN_00440600
// address: 0x440600
// body: available
// range: 0x440600-0x44071d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x44061d (push 0x44071e followed by fs-segment stack chaining); handler 0x44071e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00440600(int param_1,char param_2)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  int *piVar3;
  code *pcVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  local_c = 0;
  puStack_20 = &LAB_0044071e;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  if (param_2 != *(char *)(param_1 + 0x1f)) {
    pcVar4 = (code *)0x0;
    if (param_2 == '\0') {
      FUN_0044072c(param_1,0);
      if (*(int *)(param_1 + 4) != 0) {
        FUN_00436f50(*(int *)(param_1 + 4),0);
      }
      DeleteDC(*(HDC *)(param_1 + 0x20));
      *(undefined4 *)(param_1 + 0x20) = 0;
    }
    else if (param_2 == '\x01') {
      puVar1 = (undefined1 *)((int)register0x00000010 + -4);
      if (*(char *)(param_1 + 0x1f) == '\x02') goto LAB_00440708;
      pcVar4 = (code *)&DAT_00408260;
      puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
    }
    else {
      puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
      if (param_2 == '\x02') {
        puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
        if (*(int *)(param_1 + 4) != 0) {
          puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
          FUN_00436f50(*(int *)(param_1 + 4),0);
        }
        if (*(HDC *)(param_1 + 0x20) != (HDC)0x0) {
          DeleteDC(*(HDC *)(param_1 + 0x20));
        }
        pcVar4 = (code *)&DAT_00408228;
      }
    }
    if (pcVar4 != (code *)0x0) {
      uVar2 = FUN_00440b84(param_1);
      piVar3 = (int *)FUN_00440b9c(param_1);
      local_8 = (**(code **)(*piVar3 + 0x18))(piVar3,uVar2);
      FUN_0040579c(*(undefined4 *)(local_8 + 0xc));
      FUN_0040579c(*(undefined4 *)(local_8 + 8));
      FUN_0040579c(*(undefined4 *)(local_8 + 4));
      uVar2 = (*pcVar4)();
      *(undefined4 *)(param_1 + 0x20) = uVar2;
      if (*(int *)(param_1 + 0x20) == 0) {
        FUN_004077e0(PTR_PTR_00787334,&local_c);
        FUN_004401f0(local_c);
      }
      if (*(int *)(param_1 + 4) != 0) {
        FUN_00436f50(*(int *)(param_1 + 4),*(undefined4 *)(param_1 + 0x20));
      }
    }
    *(char *)(param_1 + 0x1f) = param_2;
    puVar1 = puStack_1c;
  }
LAB_00440708:
  puStack_1c = puVar1;
  puVar1 = puStack_1c;
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_00440725;
  puStack_20 = (undefined1 *)0x44071d;
  FUN_004052dc(&local_c,uStack_24,puVar1);
  return;
}

