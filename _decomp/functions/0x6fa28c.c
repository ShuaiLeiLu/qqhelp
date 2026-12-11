// rea decompile_all
// name: FUN_006fa28c
// address: 0x6fa28c
// body: available
// range: 0x6fa28c-0x6fa3d5 inclusive
// range: 0x6fa417-0x6fa501 inclusive
// range: 0x6fa50c-0x6fa515 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6fa2af (push 0x6fa502 followed by fs-segment stack chaining); handler 0x6fa502 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_006fa28c(int param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  int iVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 local_1c;
  undefined4 uStack_18;
  undefined4 local_14;
  undefined4 uStack_10;
  undefined4 local_8;
  
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  local_1c = 0;
  uStack_18 = 0;
  puStack_30 = &LAB_006fa502;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  iVar3 = FUN_006fa1fc(param_1);
  if ((0 < iVar3) &&
     (iVar3 = FUN_00406858(*(undefined4 *)(*(int *)(param_4 + -4) + 0x13c)), -1 < iVar3 + -1)) {
    iVar4 = 0;
    do {
      if ((((*(int *)(*(int *)(*(int *)(*(int *)(param_4 + -4) + 0x13c) + iVar4 * 8) + 0x18) <=
             param_1) &&
           (cVar2 = FUN_006c2864(*(undefined4 *)PTR_DAT_00787630,
                                 **(undefined4 **)
                                   (*(int *)(*(int *)(param_4 + -4) + 0x13c) + iVar4 * 8)),
           cVar2 == '\0')) &&
          (0 < *(int *)(*(int *)(*(int *)(param_4 + -4) + 0x13c) + 4 + iVar4 * 8))) &&
         (((*PTR_DAT_0078685c == '\0' ||
           (*(char *)(*(int *)(*(int *)(*(int *)(param_4 + -4) + 0x13c) + iVar4 * 8) + 0x80) == '\0'
           )) && ((cVar2 = FUN_0074179c(*(undefined4 *)(param_4 + -4),
                                        **(undefined4 **)
                                          (*(int *)(*(int *)(param_4 + -4) + 0x13c) + iVar4 * 8)),
                  cVar2 == '\0' &&
                  (iVar1 = *(int *)(*(int *)(*(int *)(param_4 + -4) + 0x13c) + iVar4 * 8),
                  *(char *)(iVar1 + 0x25) == '\0')))))) {
        if (param_1 == *(int *)(iVar1 + 0x18)) {
          local_14 = *(undefined4 *)(iVar1 + 0x90);
          uStack_10 = *(undefined4 *)(iVar1 + 0x94);
        }
        else {
          switch(param_1) {
          case 0:
            local_14 = *(undefined4 *)(iVar1 + 0x90);
            uStack_10 = *(undefined4 *)(iVar1 + 0x94);
            break;
          case 1:
            local_14 = *(undefined4 *)(iVar1 + 0xa8);
            uStack_10 = *(undefined4 *)(iVar1 + 0xac);
            break;
          case 2:
            local_14 = *(undefined4 *)(iVar1 + 0xc0);
            uStack_10 = *(undefined4 *)(iVar1 + 0xc4);
            break;
          default:
            local_14 = *(undefined4 *)(iVar1 + 0x90);
            uStack_10 = *(undefined4 *)(iVar1 + 0x94);
            break;
          case 4:
            local_14 = *(undefined4 *)(iVar1 + 0xd8);
            uStack_10 = *(undefined4 *)(iVar1 + 0xdc);
            break;
          case 8:
            local_14 = *(undefined4 *)(iVar1 + 0xf0);
            uStack_10 = *(undefined4 *)(iVar1 + 0xf4);
            break;
          case 0x10:
            local_14 = *(undefined4 *)(iVar1 + 0x108);
            uStack_10 = *(undefined4 *)(iVar1 + 0x10c);
            break;
          case 0x20:
            local_14 = *(undefined4 *)(iVar1 + 0x120);
            uStack_10 = *(undefined4 *)(iVar1 + 0x124);
          }
        }
        if ((double)CONCAT44(uStack_18,local_1c) < (double)CONCAT44(uStack_10,local_14)) {
          local_1c = local_14;
          uStack_18 = uStack_10;
          local_8 = iVar1;
        }
      }
      iVar4 = iVar4 + 1;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
  }
  *in_FS_OFFSET = uStack_34;
  return local_8;
}

