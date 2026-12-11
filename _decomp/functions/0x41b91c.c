// rea decompile_all
// name: FUN_0041b91c
// address: 0x41b91c
// body: available
// range: 0x41b91c-0x41b950 inclusive
// range: 0x41b9a5-0x41bae4 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x41b932 (push 0x41bae5 followed by fs-segment stack chaining); handler 0x41bae5 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0041b91c(undefined4 param_1,ushort *param_2,undefined4 param_3)

{
  undefined4 uVar1;
  undefined1 *puVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  undefined4 local_8;
  
  puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  puStack_18 = &LAB_0041bae5;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  switch(*param_2 & 0xbfff) {
  default:
    if ((*param_2 & 0x2000) == 0) {
      puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
      FUN_0041b8e8(param_1,param_2);
    }
    else {
      puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
      FUN_0041b5e0(param_1,param_2,&LAB_0041b8e0);
    }
    break;
  case 2:
    puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_0041f948(param_1,(int)**(short **)(param_2 + 4),0xfe);
    break;
  case 3:
    puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_0041f948(param_1,**(undefined4 **)(param_2 + 4),0xfc);
    break;
  case 4:
    puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_0041fb60(param_1);
    break;
  case 5:
    puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_0041fb60(param_1);
    break;
  case 6:
    puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_0041fb88(param_1);
    break;
  case 7:
    puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_0041fb60(param_1);
    break;
  case 8:
    puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_0041b8d8(param_2,&local_8);
    FUN_0041fc18(param_1,local_8);
    break;
  case 9:
  case 0xd:
    puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_0041b8b8(param_1,param_2);
    break;
  case 0xb:
    puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_0041fb38(param_1,**(short **)(param_2 + 4) != 0);
    break;
  case 0xc:
    puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_0041baf4(param_1,*(undefined4 *)(param_2 + 4));
    break;
  case 0x10:
    puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_0041f948(param_1,(int)**(char **)(param_2 + 4),0xff);
    break;
  case 0x11:
    puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_0041f948(param_1,**(undefined1 **)(param_2 + 4),1);
    break;
  case 0x12:
    puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_0041f948(param_1,**(undefined2 **)(param_2 + 4),2);
    break;
  case 0x13:
    puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_0041f948(param_1,**(undefined4 **)(param_2 + 4),4);
    break;
  case 0x14:
    uVar1 = (*(undefined4 **)(param_2 + 4))[1];
    FUN_0041fa64(param_1,uVar1,param_3,**(undefined4 **)(param_2 + 4),uVar1);
  }
  puVar2 = puStack_14;
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_0041baec;
  puStack_18 = (undefined1 *)0x41bae4;
  FUN_004059e8(&local_8,uStack_1c,puVar2);
  return;
}

