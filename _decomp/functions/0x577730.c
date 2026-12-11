// rea decompile_all
// name: FUN_00577730
// address: 0x577730
// body: available
// range: 0x577730-0x577de5 inclusive
// range: 0x577ded-0x577e65 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x577d9a (push 0x577de6 followed by fs-segment stack chaining); handler 0x577de6 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00577730(int *param_1)

{
  char cVar1;
  int *piVar3;
  undefined4 uVar2;
  undefined4 uVar4;
  undefined4 uVar5;
  int iVar6;
  undefined4 *in_FS_OFFSET;
  byte bVar7;
  undefined4 auStackY_182c [1521];
  undefined1 *puVar8;
  undefined1 *puVar9;
  undefined1 *puVar10;
  LONG local_50;
  undefined4 auStack_4c [3];
  undefined1 local_40 [12];
  tagRECT local_34;
  tagRECT local_24;
  undefined4 local_14;
  undefined4 local_10;
  int local_c;
  undefined4 local_8;
  
  bVar7 = 0;
  puVar8 = local_40 + 0x3c;
  puVar9 = local_40 + 0x3c;
  puVar10 = local_40 + 0x3c;
  local_8 = param_1;
  FUN_0046293c(param_1);
  (**(code **)(*local_8 + 0x44))(local_8,&local_24);
  if (*(char *)((int)local_8 + 0x242) == '\0') {
    cVar1 = (**(code **)(*local_8 + 0xdc))();
    if (cVar1 != '\0') goto LAB_0057776a;
    InflateRect(&local_24,-4,-4);
  }
  else {
LAB_0057776a:
    InflateRect(&local_24,-3,-3);
  }
  if ((local_8[0x96] != 0) &&
     (((byte)((char)local_8[0x99] - 2U) < 2 || ((char)local_8[0x91] != '\0')))) {
    OffsetRect(&local_24,1,1);
  }
  (**(code **)(*local_8 + 0x44))(local_8,&local_34);
  cVar1 = (**(code **)(*local_8 + 0xdc))();
  if (cVar1 != '\0') {
    cVar1 = (**(code **)(*local_8 + 0x50))();
    if (cVar1 == '\0') {
      uVar2 = FUN_0044238c();
      FUN_004426f8(uVar2,5,local_40);
    }
    else {
      piVar3 = (int *)(uint)(byte)((char)local_8[0x99] - 4);
      if (((byte)((char)local_8[0x99] - 2U) < 2) || (piVar3 = local_8, (char)local_8[0x91] != '\0'))
      {
        uVar2 = FUN_0044238c(piVar3);
        FUN_004426f8(uVar2,4,local_40);
      }
      else if (*(char *)((int)local_8 + 0x243) == '\0') {
        if (local_8[0x96] == 0) {
          if ((char)local_8[0x93] == '\0') {
            cVar1 = FUN_004045b4(local_8);
            if (cVar1 == '\0') goto LAB_00577879;
          }
          if ((char)local_8[0x91] == '\0') {
            uVar2 = FUN_0044238c();
            FUN_004426f8(uVar2,6,local_40);
            goto LAB_00577899;
          }
        }
LAB_00577879:
        uVar2 = FUN_0044238c();
        FUN_004426f8(uVar2,2,local_40);
      }
      else {
        uVar2 = FUN_0044238c();
        FUN_004426f8(uVar2,3,local_40);
      }
    }
LAB_00577899:
    uVar2 = FUN_00436ed0(local_8[0x82]);
    uVar4 = FUN_00460b1c(local_8);
    uVar5 = FUN_0044238c();
    FUN_0044262c(uVar5,uVar4,uVar2);
    uVar2 = FUN_00436ed0(local_8[0x82]);
    uVar4 = FUN_0044238c();
    FUN_004425a0(uVar4,uVar2,local_40);
    goto LAB_00577d58;
  }
  if (*(char *)((int)local_8 + 0x242) != '\0') {
    cVar1 = (**(code **)(*local_8 + 0x50))();
    if (cVar1 == '\0') {
      uVar2 = (**(code **)(*local_8 + 0x50))();
      FUN_00577344(&local_34,uVar2);
      InflateRect(&local_34,-1,-1);
      uVar2 = (**(code **)(*local_8 + 0x50))();
      FUN_00577514(&local_34,uVar2);
      InflateRect(&local_34,-1,-1);
      FUN_0043652c(*(undefined4 *)(local_8[0x82] + 0x14),local_8[0x1c]);
      FUN_00436904(local_8[0x82],&local_34);
      goto LAB_00577d58;
    }
    uVar2 = (**(code **)(*local_8 + 0x50))();
    FUN_00577344(&local_34,uVar2);
    InflateRect(&local_34,-1,-1);
    uVar2 = (**(code **)(*local_8 + 0x50))();
    FUN_00577514(&local_34,uVar2);
    InflateRect(&local_34,-1,-1);
    if (((byte)((char)local_8[0x99] - 2U) < 2) || ((char)local_8[0x91] != '\0')) {
      uVar2 = FUN_00573124(local_8[0x1c],10);
      FUN_0043652c(*(undefined4 *)(local_8[0x82] + 0x14),uVar2);
      FUN_00436904(local_8[0x82],&local_34);
      goto LAB_00577d58;
    }
    if (*(char *)((int)local_8 + 0x243) != '\0') {
      FUN_0057761c(&local_34);
      if ((char)local_8[0x86] == '\0') {
        local_10 = FUN_00573334(local_8[0x85],0xb4,puVar8);
        local_c = FUN_00573124(local_10,0x1e);
      }
      else {
        local_c = local_8[0x85];
        local_10 = FUN_005731a0(0xffffff,local_c,0xbe);
      }
      FUN_00574020(local_8[0x82],&local_34,2);
      goto LAB_00577d58;
    }
    if (local_8[0x96] == 0) {
      if ((char)local_8[0x93] == '\0') {
        cVar1 = FUN_004045b4(local_8);
        if (cVar1 == '\0') goto LAB_00577aed;
      }
      if ((char)local_8[0x91] == '\0') {
        FUN_0057761c(&local_34);
        uVar2 = FUN_00573160(local_8[0x1c],0x1e,puVar9);
        cVar1 = FUN_005732cc(local_8[0x87],0xff00000f);
        if (cVar1 == '\0') {
          iVar6 = local_8[0x87];
        }
        else {
          iVar6 = FUN_00573124(local_8[0x87],0x1e);
        }
        local_c = FUN_005731a0(iVar6,uVar2,0xa0);
        local_10 = FUN_005731a0(iVar6,uVar2,0x3c);
        FUN_00574020(local_8[0x82],&local_34,2);
        goto LAB_00577d58;
      }
    }
LAB_00577aed:
    FUN_0057761c(&local_34);
    goto LAB_00577d58;
  }
  if (local_8[0x96] == 0) {
    if ((char)local_8[0x93] == '\0') {
      cVar1 = FUN_004045b4(local_8);
      if (cVar1 != '\0') goto LAB_00577b93;
LAB_00577b9f:
      if (*(char *)((int)local_8 + 0x249) == '\0') goto LAB_00577bda;
    }
    else {
LAB_00577b93:
      if ((char)local_8[0x91] != '\0') goto LAB_00577b9f;
    }
    FUN_00573508(local_8[0x82],&local_34,0xff000006);
    local_34.left = local_50;
    *(undefined4 *)(local_40 + (uint)bVar7 * -8 + 0x10) =
         *(undefined4 *)(local_40 + (uint)bVar7 * -8 + -0xc);
    *(undefined4 *)(local_40 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 0x14) =
         *(undefined4 *)(local_40 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + -8);
    *(undefined4 *)
     ((int)(local_40 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 0x14) + ((uint)bVar7 * -2 + 1) * 4) =
         *(undefined4 *)
          ((int)(local_40 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + -8) + ((uint)bVar7 * -2 + 1) * 4);
  }
LAB_00577bda:
  if (local_8[0x1c] == -0xfffff1) {
    if (local_8[0x96] == 0) {
      FUN_005736dc(local_8[0x82],&local_34,(char)local_8[0x91]);
      local_34.left = local_50;
      *(undefined4 *)(local_40 + (uint)bVar7 * -8 + 0x10) =
           *(undefined4 *)(local_40 + (uint)bVar7 * -8 + -0xc);
      *(undefined4 *)(local_40 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 0x14) =
           *(undefined4 *)(local_40 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + -8);
      *(undefined4 *)
       ((int)(local_40 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 0x14) + ((uint)bVar7 * -2 + 1) * 4) =
           *(undefined4 *)
            ((int)(local_40 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + -8) + ((uint)bVar7 * -2 + 1) * 4
            );
    }
    else if (((byte)((char)local_8[0x99] - 2U) < 2) || ((char)local_8[0x91] != '\0')) {
      FUN_00573880(local_8[0x82],&local_34,4);
      local_34.left = local_50;
      *(undefined4 *)(local_40 + (uint)bVar7 * -8 + 0x10) =
           *(undefined4 *)(local_40 + (uint)bVar7 * -8 + -0xc);
      *(undefined4 *)(local_40 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 0x14) =
           *(undefined4 *)(local_40 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + -8);
      *(undefined4 *)
       ((int)(local_40 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 0x14) + ((uint)bVar7 * -2 + 1) * 4) =
           *(undefined4 *)
            ((int)(local_40 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + -8) + ((uint)bVar7 * -2 + 1) * 4
            );
    }
    else {
      FUN_00573880(local_8[0x82],&local_34,7);
      local_34.left = local_50;
      *(undefined4 *)(local_40 + (uint)bVar7 * -8 + 0x10) =
           *(undefined4 *)(local_40 + (uint)bVar7 * -8 + -0xc);
      *(undefined4 *)(local_40 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 0x14) =
           *(undefined4 *)(local_40 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + -8);
      *(undefined4 *)
       ((int)(local_40 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 0x14) + ((uint)bVar7 * -2 + 1) * 4) =
           *(undefined4 *)
            ((int)(local_40 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + -8) + ((uint)bVar7 * -2 + 1) * 4
            );
    }
  }
  else if (local_8[0x96] == 0) {
    FUN_00573790(local_8[0x82],&local_34,local_8[0x1c]);
    local_34.left = local_50;
    *(undefined4 *)(local_40 + (uint)bVar7 * -8 + 0x10) =
         *(undefined4 *)(local_40 + (uint)bVar7 * -8 + -0xc);
    *(undefined4 *)(local_40 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 0x14) =
         *(undefined4 *)(local_40 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + -8);
    *(undefined4 *)
     ((int)(local_40 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 0x14) + ((uint)bVar7 * -2 + 1) * 4) =
         *(undefined4 *)
          ((int)(local_40 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + -8) + ((uint)bVar7 * -2 + 1) * 4);
  }
  else if (((byte)((char)local_8[0x99] - 2U) < 2) || ((char)local_8[0x91] != '\0')) {
    FUN_00573b20(local_8[0x82],&local_34,local_8[0x1c]);
    local_34.left = local_50;
    *(undefined4 *)(local_40 + (uint)bVar7 * -8 + 0x10) =
         *(undefined4 *)(local_40 + (uint)bVar7 * -8 + -0xc);
    *(undefined4 *)(local_40 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 0x14) =
         *(undefined4 *)(local_40 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + -8);
    *(undefined4 *)
     ((int)(local_40 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 0x14) + ((uint)bVar7 * -2 + 1) * 4) =
         *(undefined4 *)
          ((int)(local_40 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + -8) + ((uint)bVar7 * -2 + 1) * 4);
  }
  else {
    FUN_00573790(local_8[0x82],&local_34,local_8[0x1c]);
    local_34.left = local_50;
    *(undefined4 *)(local_40 + (uint)bVar7 * -8 + 0x10) =
         *(undefined4 *)(local_40 + (uint)bVar7 * -8 + -0xc);
    *(undefined4 *)(local_40 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 0x14) =
         *(undefined4 *)(local_40 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + -8);
    *(undefined4 *)
     ((int)(local_40 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 0x14) + ((uint)bVar7 * -2 + 1) * 4) =
         *(undefined4 *)
          ((int)(local_40 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + -8) + ((uint)bVar7 * -2 + 1) * 4);
  }
  FUN_0043652c(*(undefined4 *)(local_8[0x82] + 0x14),local_8[0x1c]);
  FUN_00436904(local_8[0x82],&local_34);
LAB_00577d58:
  if (((local_8[0x96] != 0) && ((char)local_8[0x99] == '\x03')) && ((char)local_8[0x97] != '\0')) {
    local_14 = FUN_0043b30c(PTR_LAB_00434d90,1);
    uVar2 = *in_FS_OFFSET;
    *in_FS_OFFSET = auStackY_182c + 0x5f1;
    (**(code **)(*local_8 + 0x118))(local_8,local_14);
    FUN_00436500(*(undefined4 *)(local_8[0x82] + 0x14),local_14);
    FUN_00436904(local_8[0x82],&local_34);
    *in_FS_OFFSET = uVar2;
    FUN_004043ac(local_14,uVar2,puVar10);
    return;
  }
  FUN_00436dcc(local_8[0x82],local_8[0x1a]);
  FUN_0043652c(*(undefined4 *)(local_8[0x82] + 0x14),local_8[0x1c]);
  (**(code **)(*local_8 + 0x114))();
  cVar1 = FUN_005768a4(local_8);
  if (cVar1 != '\0') {
    cVar1 = FUN_004045b4(local_8);
    if ((cVar1 != '\0') && (*(char *)((int)local_8 + 0x25d) != '\0')) {
      FUN_00573fb0(local_8[0x82],&local_24,&local_50);
    }
  }
  return;
}

