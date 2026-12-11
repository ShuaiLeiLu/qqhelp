// rea decompile_all
// name: FUN_004223cc
// address: 0x4223cc
// body: available
// range: 0x4223cc-0x4224f6 inclusive
// range: 0x422523-0x422572 inclusive
// range: 0x42261c-0x422706 inclusive
// range: 0x42270e-0x422741 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4223f5 (push 0x422742 followed by fs-segment stack chaining); handler 0x422742 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4224b5 (push 0x422707 followed by fs-segment stack chaining); handler 0x422707 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004223cc(undefined4 param_1,undefined4 param_2)

{
  undefined4 *puVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  short *psVar6;
  undefined2 extraout_var;
  undefined4 *in_FS_OFFSET;
  undefined4 local_3c;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined4 *puStack_30;
  undefined4 local_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  int iVar7;
  int local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  local_14 = 6;
  do {
    local_c = 0;
    local_14 = local_14 + -1;
  } while (local_14 != 0);
  LOCK();
  UNLOCK();
  puStack_28 = &LAB_00422742;
  local_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_2c;
  puStack_30 = (undefined4 *)0x422406;
  local_8 = param_1;
  FUN_00406b60(&local_c,PTR_DAT_00401314);
  puStack_30 = (undefined4 *)0x422414;
  FUN_00406b60(&local_10,PTR_DAT_00401314);
  puStack_30 = (undefined4 *)0x42241c;
  FUN_0041b434(local_8);
  puStack_30 = (undefined4 *)0x422423;
  iVar3 = FUN_00422384(0);
  if (iVar3 == 0x100) {
    iVar7 = 8;
  }
  else {
    iVar7 = iVar3;
  }
  puStack_30 = (undefined4 *)0x422440;
  iVar4 = FUN_004221a8(0);
  if (1 < iVar4) {
    puStack_30 = (undefined4 *)0x42244c;
    cVar2 = FUN_004221d8(param_2,0);
    if (cVar2 == '\0') {
      *in_FS_OFFSET = local_2c;
      puStack_24 = &LAB_00422749;
      puStack_28 = (undefined1 *)0x42272e;
      FUN_00405f54(&local_3c,PTR_DAT_00401160,2);
      puStack_28 = (undefined1 *)0x422741;
      FUN_00405f54(&local_14,PTR_DAT_00401314,3);
      return;
    }
  }
  puStack_30 = (undefined4 *)0x422460;
  FUN_00422314(param_2,0,&local_c);
  puStack_30 = (undefined4 *)0x42246c;
  FUN_00422250(param_2,0,&local_10);
  puStack_30 = (undefined4 *)0x42247d;
  FUN_00406a40(local_10,PTR_DAT_00401314,&local_14);
  puStack_30 = &local_3c;
  puStack_34 = (undefined1 *)0x422489;
  uVar5 = FUN_00406860(local_c);
  puStack_34 = (undefined1 *)0x422497;
  FUN_00421c28(local_c,uVar5,CONCAT22(extraout_var,(short)iVar7));
  puStack_30 = (undefined4 *)0x4224a2;
  FUN_0041b874(local_8,&local_3c);
  puStack_30 = (undefined4 *)0x4224aa;
  FUN_00421e1c(local_8);
  puStack_34 = &LAB_00422707;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  puStack_30 = (undefined4 *)((int)register0x00000010 + -4);
  do {
    local_3c = 0;
    uVar5 = FUN_00406860(local_14);
    psVar6 = (short *)FUN_00422140(param_2,local_14,uVar5);
    if (psVar6 != (short *)0x0) {
      if (iVar3 < 0xc) {
        if (iVar3 == 0xb) {
          local_3c = 0x422631;
          FUN_0041fb38(&local_2c,*psVar6 != 0);
        }
        else {
          switch(iVar3) {
          default:
LAB_004226bf:
            local_3c = 0x4226c7;
            FUN_0041b434(&local_2c);
            break;
          case 2:
            local_3c = 0x422583;
            FUN_0041f948(&local_2c,(int)*psVar6,0xfe);
            break;
          case 3:
            local_3c = 0x422597;
            FUN_0041f948(&local_2c,*(undefined4 *)psVar6,0xfc);
            break;
          case 4:
            local_3c = 0x4225a9;
            FUN_0041fb60(&local_2c);
            break;
          case 5:
            local_3c = 0x4225bb;
            FUN_0041fb60(&local_2c);
            break;
          case 6:
            local_3c = 0x4225cd;
            FUN_0041fb88(&local_2c);
            break;
          case 7:
            local_3c = 0x4225df;
            FUN_0041fb60(&local_2c);
            break;
          case 8:
            local_3c = 0x4225f1;
            FUN_0041fc18(&local_2c,*(undefined4 *)psVar6);
            break;
          case 9:
            local_3c = 0x422603;
            FUN_0041fc7c(&local_2c,*(undefined4 *)psVar6);
            break;
          case 10:
            local_3c = 0x422617;
            FUN_0041f948(&local_2c,*(undefined4 *)psVar6,0xfc);
          }
        }
      }
      else if (iVar3 < 0x13) {
        if (iVar3 == 0x12) {
          local_3c = 0x422689;
          FUN_0041f948(&local_2c,*psVar6,2);
        }
        else if (iVar3 == 0xc) {
          local_3c = 0x422641;
          FUN_0041b874(&local_2c,psVar6);
        }
        else if (iVar3 == 0xd) {
          local_3c = 0x422653;
          FUN_0041fc50(&local_2c,*(undefined4 *)psVar6);
        }
        else if (iVar3 == 0x10) {
          local_3c = 0x422665;
          FUN_0041f948(&local_2c,(int)(char)*psVar6,0xff);
        }
        else {
          if (iVar3 != 0x11) goto LAB_004226bf;
          local_3c = 0x422677;
          FUN_0041f948(&local_2c,(char)*psVar6,1);
        }
      }
      else if (iVar3 == 0x13) {
        local_3c = 0x42269a;
        FUN_0041f948(&local_2c,*(undefined4 *)psVar6,4);
      }
      else if (iVar3 == 0x14) {
        local_3c = *(undefined4 *)(psVar6 + 2);
        FUN_0041fa64(&local_2c);
      }
      else {
        if (iVar3 != 0x100) goto LAB_004226bf;
        local_3c = 0x4226bd;
        FUN_0041fb9c(&local_2c,*(undefined4 *)psVar6);
      }
      local_3c = 0x4226cf;
      local_3c = FUN_00406860(local_14);
      FUN_00422118(local_8,&local_2c,local_14);
    }
    local_3c = 0x4226e9;
    cVar2 = FUN_004222a8(&local_14,local_10);
    puVar1 = puStack_30;
    if (cVar2 == '\0') {
      *in_FS_OFFSET = uStack_38;
      puStack_30 = (undefined4 *)0x42270e;
      puStack_34 = (undefined1 *)0x422706;
      FUN_00421e3c(local_8,uStack_38,puVar1);
      return;
    }
  } while( true );
}

