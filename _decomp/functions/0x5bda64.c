// rea decompile_all
// name: FUN_005bda64
// address: 0x5bda64
// body: available
// range: 0x5bda64-0x5bdc89 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5bda85 (push 0x5bdc8a followed by fs-segment stack chaining); handler 0x5bdc8a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005bda64(int param_1,int *param_2,int param_3,undefined4 param_4)

{
  undefined1 *puVar1;
  char cVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined3 uStack_8;
  undefined1 local_5;
  
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  uStack_8 = 0;
  local_5 = 0;
  local_c = 0;
  local_10 = 0;
  local_14 = 0;
  local_18 = 0;
  puStack_2c = &LAB_005bdc8a;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  FUN_004052dc(param_4);
  FUN_005bd8cc(param_1,param_2,param_3);
  cVar2 = FUN_0059a498(param_1,*param_2,&DAT_005bdca4);
  if (cVar2 == '\0') {
    if (param_3 < *param_2) goto LAB_005bdc6f;
    FUN_005bd904(param_1,param_2,param_3,&local_c);
  }
  else {
    local_5 = *(undefined1 *)(param_1 + -1 + *param_2);
    *param_2 = *param_2 + 1;
    if (param_3 < *param_2) goto LAB_005bdc6f;
    FUN_005bd998(param_1,local_5,param_2,&local_c,param_3);
    *param_2 = *param_2 + 1;
  }
  FUN_004055e8(param_4,local_c,&DAT_005bdcb0);
  while( true ) {
    FUN_005bd8cc(param_1,param_2,param_3);
    if ((param_3 < *param_2) ||
       (((*(char *)(param_1 + -1 + *param_2) == '/' && (*param_2 = *param_2 + 1, param_3 < *param_2)
         ) || (*(char *)(param_1 + -1 + *param_2) == '>')))) break;
    FUN_005bd904(param_1,param_2,param_3,&local_c);
    if (param_3 < *param_2) break;
    if (*(char *)(param_1 + -1 + *param_2) == '=') {
      *param_2 = *param_2 + 1;
      FUN_005bd8cc(param_1,param_2,param_3);
      cVar2 = FUN_0059a498(param_1,*param_2,&DAT_005bdca4);
      if (cVar2 == '\0') {
        cVar2 = FUN_0059a348(local_c,s_CONTENT_005bdcbc);
        if (cVar2 == '\0') {
          FUN_005bda38(param_1,0x20,param_2,param_3);
        }
        else {
          FUN_005bd9f4(param_1,0x20,param_2,&local_18,param_3);
          FUN_0040565c(param_4,3);
        }
      }
      else {
        local_5 = *(undefined1 *)(param_1 + -1 + *param_2);
        *param_2 = *param_2 + 1;
        cVar2 = FUN_0059a348(local_c,s_CONTENT_005bdcbc);
        if (cVar2 == '\0') {
          FUN_005bd9d4(param_1,local_5,param_2,param_3);
          *param_2 = *param_2 + 1;
        }
        else {
          FUN_005bd998(param_1,local_5,param_2,&local_10,param_3);
          FUN_0040565c(param_4,3);
          *param_2 = *param_2 + 1;
          if (param_3 < *param_2) break;
          cVar2 = FUN_0059a498(param_1,*param_2,&DAT_005bdcd8);
          if (cVar2 == '\0') {
            FUN_005bd998(param_1,local_5,param_2,&local_14,param_3);
            FUN_004055a4(param_4,local_14);
            *param_2 = *param_2 + 1;
          }
        }
      }
    }
    else {
      *param_2 = *param_2 + 1;
    }
  }
LAB_005bdc6f:
  puVar1 = puStack_28;
  *in_FS_OFFSET = uStack_30;
  puStack_28 = &LAB_005bdc91;
  puStack_2c = (undefined1 *)0x5bdc89;
  FUN_00405300(&local_18,4,puVar1);
  return;
}

