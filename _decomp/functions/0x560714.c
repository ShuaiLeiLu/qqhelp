// rea decompile_all
// name: FUN_00560714
// address: 0x560714
// body: available
// range: 0x560714-0x56165b inclusive
// range: 0x561666-0x561c99 inclusive
// range: 0x561ca4-0x561cea inclusive
// range: 0x561cf2-0x5622eb inclusive
// range: 0x562330-0x562373 inclusive
// range: 0x56237b-0x5623ad inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x560735 (push 0x5623ae followed by fs-segment stack chaining); handler 0x5623ae lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x560997 (push 0x561ceb followed by fs-segment stack chaining); handler 0x561ceb lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5613a4 (push 0x56165c followed by fs-segment stack chaining); handler 0x56165c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x561b06 (push 0x561c9a followed by fs-segment stack chaining); handler 0x561c9a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x561d6e (push 0x562374 followed by fs-segment stack chaining); handler 0x562374 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x562206 (push 0x5622ec followed by fs-segment stack chaining); handler 0x5622ec lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_00560714(int *param_1)

{
  int *piVar1;
  int **ppiVar2;
  char cVar3;
  undefined2 uVar4;
  short sVar5;
  int iVar6;
  undefined4 uVar7;
  int *piVar8;
  undefined1 *puVar9;
  int iVar10;
  int iVar11;
  int *piVar12;
  undefined4 *puVar13;
  undefined4 *puVar14;
  int *in_FS_OFFSET;
  undefined1 uVar15;
  bool bVar16;
  byte bVar17;
  float10 in_ST0;
  int *apiStack_183c [1528];
  int **ppiStack_5c;
  int **ppiStack_58;
  int **ppiStack_54;
  int **local_50;
  int **local_4c;
  int **local_48;
  int **local_44;
  int *local_40;
  int **local_3c;
  undefined1 **local_38;
  undefined4 uStack_34;
  int **local_30;
  undefined1 *local_2c;
  int local_28;
  int *local_24;
  undefined1 *local_20;
  int iVar18;
  int *local_10;
  int *local_c;
  int *local_8;
  
  bVar17 = 0;
  local_20 = (undefined1 *)(apiStack_183c + 0x60e);
  local_10 = (int *)0x2a;
  do {
    local_10 = (int *)((int)local_10 + -1);
  } while (local_10 != (int *)0x0);
  local_24 = (int *)&LAB_005623ae;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_28;
  local_2c = (undefined1 *)0x560740;
  local_8 = param_1;
  FUN_00562de4(param_1);
  if (DAT_0078cd44 == (int *)0x0) {
    local_2c = (undefined1 *)0x561cfd;
    iVar6 = (**(code **)(*(int *)local_8[0x17] + 0x14))();
    puVar9 = local_20;
    if (iVar6 < 1) {
      *in_FS_OFFSET = local_28;
      local_20 = &LAB_005623b5;
      local_24 = (int *)0x562398;
      FUN_00405300(apiStack_183c + 0x5b9,0x3e,puVar9);
      local_24 = (int *)0x5623a0;
      FUN_004052dc(apiStack_183c + 0x5fb);
      local_24 = (int *)0x5623ad;
      FUN_00405300(&local_2c,3);
      return;
    }
    local_2c = (undefined1 *)0x561d16;
    local_c = (int *)FUN_0047dac0(PTR_LAB_0047cc00,1,s_1_tmp_005624c4);
    local_2c = (undefined1 *)0x561d23;
    FUN_0047e018(local_c,1);
    local_2c = (undefined1 *)0x561d31;
    FUN_0047e07c(local_c,local_8[0x17]);
    local_2c = (undefined1 *)0x561d3d;
    local_10 = (int *)FUN_0040437c(PTR_PTR_00426744,1);
    local_2c = (undefined1 *)0x561d4a;
    FUN_0042bab0(local_10,1);
    local_2c = (undefined1 *)0x561d56;
    piVar8 = (int *)FUN_0040437c(PTR_PTR_00426744,1);
    local_2c = (undefined1 *)0x561d63;
    FUN_0042bab0(piVar8,1);
    local_30 = (int **)&LAB_00562374;
    uStack_34 = *in_FS_OFFSET;
    *in_FS_OFFSET = (int)&uStack_34;
    local_38 = (undefined1 **)0x561d7c;
    local_2c = (undefined1 *)(apiStack_183c + 0x60e);
    (**(code **)(*local_c + 0x44))(local_c,local_10);
    local_38 = (undefined1 **)0x561d8a;
    FUN_0047e07c(local_c,local_8[0x17]);
    local_38 = (undefined1 **)0x561d92;
    iVar6 = (**(code **)(*local_10 + 0x14))();
    if (-1 < iVar6 + -1) {
      uVar15 = iVar6 == 0;
      iVar6 = 0;
      do {
        local_38 = (undefined1 **)0x561db7;
        (**(code **)(*local_10 + 0xc))(local_10,iVar6,apiStack_183c + 0x5c5);
        local_38 = (undefined1 **)0x561dc8;
        FUN_0040c810(apiStack_183c[0x5c5],apiStack_183c + 0x5c6);
        local_38 = (undefined1 **)0x561dd8;
        FUN_004056e8(apiStack_183c[0x5c6],s_GLOBALINFO_005623dc);
        if (!(bool)uVar15) {
          local_38 = (undefined1 **)0x561def;
          (**(code **)(*local_10 + 0xc))(local_10,iVar6,apiStack_183c + 0x5c4);
          local_38 = (undefined1 **)0x561e00;
          (**(code **)(*local_c + 0x40))(local_c,apiStack_183c[0x5c4],piVar8);
          local_38 = (undefined1 **)0x561e08;
          iVar18 = (**(code **)(*piVar8 + 0x14))();
          if (-1 < iVar18 + -1) {
            iVar18 = 0;
            do {
              local_38 = (undefined1 **)&DAT_005624d4;
              local_3c = &local_24;
              local_40 = (int *)0x561e36;
              (**(code **)(*piVar8 + 0xc))(piVar8,iVar18,apiStack_183c + 0x5c3);
              local_40 = apiStack_183c[0x5c3];
              local_44 = (int **)0x561e4e;
              (**(code **)(*local_10 + 0xc))(local_10,iVar6,apiStack_183c + 0x5c2);
              piVar12 = local_40;
              local_40 = (int *)0x561e5c;
              (**(code **)*local_c)(local_c,apiStack_183c[0x5c2],piVar12);
              if (local_8[0x1ea0] == 0) {
LAB_00562129:
                local_38 = (undefined1 **)0x562137;
                FUN_0040c978(local_24,apiStack_183c + 0x5bd);
                local_38 = (undefined1 **)0x562145;
                FUN_00405374(&local_24,apiStack_183c[0x5bd]);
                local_38 = (undefined1 **)0x562152;
                iVar11 = FUN_004058e0(&DAT_0056242c,local_24);
                if (0 < iVar11) {
                  local_38 = (undefined1 **)0x562167;
                  iVar11 = FUN_004058e0(&DAT_00562400,local_24);
                  if (iVar11 < 1) {
                    local_38 = (undefined1 **)0x562181;
                    FUN_004055e8(&local_24,*(undefined4 *)(local_8[0x1e22] + 8),local_24);
                  }
                  local_38 = (undefined1 **)0x562189;
                  cVar3 = FUN_0040d7ec(local_24);
                  if (cVar3 != '\0') {
                    local_38 = (undefined1 **)0x56219f;
                    iVar11 = FUN_00406858(local_8[0x1e23]);
                    local_38 = (undefined1 **)(iVar11 + 1);
                    local_3c = (int **)0x5621bf;
                    local_20 = (undefined1 *)local_38;
                    FUN_00406a34(local_8 + 0x1e23,PTR_DAT_004b5eb0,1);
                    local_4c = (int **)(local_8[0x1e23] + -0x38 + (int)local_20 * 0x38);
                    local_38 = (undefined1 **)0x5621e7;
                    FUN_004052dc(local_4c + 2);
                    local_38 = (undefined1 **)0x5621f2;
                    FUN_004052dc(local_4c + 1);
                    local_4c[10] = local_8;
                    local_3c = (int **)&LAB_005622ec;
                    local_40 = (int *)*in_FS_OFFSET;
                    *in_FS_OFFSET = (int)(apiStack_183c + 0x5ff);
                    local_44 = (int **)0x562215;
                    local_38 = (undefined1 **)(apiStack_183c + 0x60e);
                    piVar12 = (int *)FUN_0043b30c(PTR_LAB_00434d90,1);
                    *local_4c = piVar12;
                    local_44 = (int **)0x562226;
                    (**(code **)(*piVar12 + 0x4c))(piVar12,local_24);
                    local_44 = (int **)0x562230;
                    cVar3 = FUN_0043b9c8(*local_4c);
                    if (cVar3 != '\a') {
                      local_44 = (int **)0x562240;
                      FUN_0043c8ec(*local_4c,7);
                      local_44 = (int **)0xff00ff;
                      local_48 = (int **)0x56224f;
                      local_48 = (int **)(**(code **)(**local_4c + 0x20))();
                      local_4c = apiStack_183c + 0x5f7;
                      local_50 = (int **)0x56225e;
                      uVar7 = (**(code **)(*apiStack_183c[0x5f7] + 0x2c))();
                      local_50 = (int **)0x562269;
                      FUN_00407b64(0,0,uVar7);
                      local_48 = (int **)0x562278;
                      FUN_00523bc4(*local_4c,apiStack_183c + 0x5f7,0xff);
                    }
                    *in_FS_OFFSET = (int)local_40;
                    local_38 = (undefined1 **)&DAT_005622f3;
                    local_3c = (int **)0x562296;
                    (**(code **)(*piVar8 + 0xc))(piVar8,iVar18,apiStack_183c + 0x5bb);
                    local_3c = (int **)0x5622a7;
                    FUN_0040c810(apiStack_183c[0x5bb],apiStack_183c + 0x5bc);
                    local_3c = (int **)0x5622b8;
                    FUN_00405330(local_4c + 2,apiStack_183c[0x5bc]);
                    local_3c = (int **)0x5622c9;
                    (**(code **)(*local_10 + 0xc))(local_10,iVar6,apiStack_183c + 0x5b9);
                    local_3c = (int **)0x5622da;
                    FUN_0040c810(apiStack_183c[0x5b9],apiStack_183c + 0x5ba);
                    local_3c = (int **)0x5622eb;
                    FUN_00405330(local_4c + 1,apiStack_183c[0x5ba]);
                    return;
                  }
                }
              }
              else {
                local_38 = (undefined1 **)0x561e79;
                iVar11 = FUN_004058e0(&DAT_00562458,local_24);
                bVar16 = iVar11 == 0;
                if (iVar11 < 1) goto LAB_00562129;
                local_38 = (undefined1 **)0x561e8e;
                FUN_004056e8(local_24,&DAT_00562458);
                if (!bVar16) {
                  local_38 = (undefined1 **)0x561ea2;
                  iVar11 = FUN_00406858(local_8[0x1e23]);
                  local_38 = (undefined1 **)(iVar11 + 1);
                  local_3c = (int **)0x561ec2;
                  local_20 = (undefined1 *)local_38;
                  FUN_00406a34(local_8 + 0x1e23,PTR_DAT_004b5eb0,1);
                  puVar9 = local_20;
                  iVar10 = (int)local_20 * 7;
                  iVar11 = local_8[0x1e23] + -0x38 + (int)local_20 * 0x38;
                  local_38 = (undefined1 **)0x561eed;
                  (**(code **)(*piVar8 + 0xc))(piVar8,iVar18,apiStack_183c + 0x5c0);
                  local_38 = (undefined1 **)0x561efe;
                  FUN_0040c810(apiStack_183c[0x5c0],apiStack_183c + 0x5c1);
                  local_38 = (undefined1 **)0x561f0c;
                  FUN_00405330(iVar11 + 8,apiStack_183c[0x5c1]);
                  local_38 = (undefined1 **)0x561f1d;
                  (**(code **)(*local_10 + 0xc))(local_10,iVar6,apiStack_183c + 0x5be);
                  local_38 = (undefined1 **)0x561f2e;
                  FUN_0040c810(apiStack_183c[0x5be],apiStack_183c + 0x5bf);
                  local_38 = (undefined1 **)0x561f3c;
                  FUN_00405330(iVar11 + 4,apiStack_183c[0x5bf]);
                  *(int **)(iVar11 + 0x28) = local_8;
                  local_38 = (undefined1 **)&local_28;
                  local_3c = (int **)0x561f58;
                  FUN_0055abd8(2,local_24,&DAT_0056245c);
                  local_38 = (undefined1 **)0x561f6a;
                  local_38 = (undefined1 **)FUN_0055d480(4,local_28,&DAT_0056247c);
                  local_3c = apiStack_183c + 0x5f7;
                  local_40 = (int *)0x561f81;
                  local_40 = (int *)FUN_0055d480(3,local_28,&DAT_0056247c);
                  local_44 = (int **)0x561f94;
                  local_44 = (int **)FUN_0055d480(2,local_28,&DAT_0056247c);
                  local_48 = (int **)0x561fa7;
                  uVar7 = FUN_0055d480(1,local_28,&DAT_0056247c);
                  piVar12 = local_40;
                  local_40 = (int *)0x561fae;
                  FUN_00407b64(uVar7,local_44,piVar12);
                  local_38 = (undefined1 **)iVar10;
                  puVar13 = (undefined4 *)(iVar11 + 0x10 + (uint)bVar17 * -8);
                  *(int **)(iVar11 + 0xc) = apiStack_183c[0x5f7];
                  puVar14 = puVar13 + (uint)bVar17 * -2 + 1;
                  *puVar13 = apiStack_183c[(uint)bVar17 * -2 + 0x5f8];
                  *puVar14 = apiStack_183c[(uint)bVar17 * -2 + (uint)bVar17 * -2 + 0x5f9];
                  puVar14[(uint)bVar17 * -2 + 1] =
                       (apiStack_183c + (uint)bVar17 * -2 + (uint)bVar17 * -2 + 0x5f9)
                       [(uint)bVar17 * -2 + 1];
                  local_38 = (undefined1 **)&local_28;
                  local_3c = (int **)0x561fd0;
                  FUN_0055abd8(3,local_24,&DAT_0056245c);
                  local_38 = (undefined1 **)0x561fe2;
                  sVar5 = FUN_0055d480(1,local_28,&DAT_0056247c);
                  *(short *)(iVar11 + 0x1c) = sVar5;
                  if (sVar5 < 1) {
                    *(undefined2 *)(iVar11 + 0x1c) = 1;
                  }
                  local_38 = (undefined1 **)0x562006;
                  sVar5 = FUN_0055d480(2,local_28,&DAT_0056247c);
                  *(short *)(iVar11 + 0x1e) = sVar5;
                  if (sVar5 < 0) {
                    *(undefined2 *)(iVar11 + 0x1e) = 0;
                  }
                  local_38 = &local_2c;
                  local_3c = (int **)0x56202d;
                  FUN_0055abd8(3,local_28,&DAT_0056247c);
                  if (local_2c == (undefined1 *)0x0) {
                    *(undefined2 *)(iVar11 + 0x20) = 0;
                  }
                  else {
                    local_38 = (undefined1 **)0x56203b;
                    sVar5 = FUN_0040d214(local_2c);
                    *(short *)(iVar11 + 0x20) = sVar5;
                    if (sVar5 < 0) {
                      *(undefined2 *)(iVar11 + 0x20) = 0;
                    }
                  }
                  local_38 = &local_2c;
                  local_3c = (int **)0x56206a;
                  FUN_0055abd8(4,local_28,&DAT_0056247c);
                  if (local_2c == (undefined1 *)0x0) {
                    *(undefined2 *)(iVar11 + 0x22) = 1;
                  }
                  else {
                    local_38 = (undefined1 **)0x562078;
                    uVar4 = FUN_0040d214(local_2c);
                    *(undefined2 *)(iVar11 + 0x22) = uVar4;
                  }
                  if ((int)*(short *)(iVar11 + 0x2c) + (int)*(short *)(iVar11 + 0x2e) +
                      (int)*(short *)(iVar11 + 0x30) + (int)*(short *)(iVar11 + 0x32) == 0) {
                    if (*(short *)(iVar11 + 0x20) == 0) {
                      local_38 = (undefined1 **)0x5620d1;
                      iVar10 = FUN_0055aa54(iVar11 + 0xc,0);
                      *(short *)(iVar11 + 0x2c) = (short)(iVar10 / (*(short *)(iVar11 + 0x1c) * 3));
                      local_38 = (undefined1 **)0x5620eb;
                      iVar10 = FUN_0055aa68(iVar11 + 0xc,0);
                      *(short *)(iVar11 + 0x2e) =
                           (short)(iVar10 / ((*(short *)(iVar11 + 0x1e) + 1) * 3));
                      *(undefined2 *)(iVar11 + 0x30) = *(undefined2 *)(iVar11 + 0x2c);
                      *(undefined2 *)(iVar11 + 0x32) = *(undefined2 *)(iVar11 + 0x2e);
                    }
                    else {
                      *(undefined2 *)(iVar11 + 0x2c) = *(undefined2 *)(iVar11 + 0x20);
                      *(undefined2 *)(iVar11 + 0x2e) = *(undefined2 *)(iVar11 + 0x20);
                      *(undefined2 *)(iVar11 + 0x30) = *(undefined2 *)(iVar11 + 0x20);
                      *(undefined2 *)(iVar11 + 0x32) = *(undefined2 *)(iVar11 + 0x20);
                    }
                  }
                  local_38 = (undefined1 **)0x562121;
                  uVar7 = FUN_0055d570(local_8,local_8[0x1e23] + -0x38 + (int)puVar9 * 0x38);
                  *(undefined4 *)(iVar11 + 0x34) = uVar7;
                }
              }
              iVar18 = iVar18 + 1;
              local_3c = (int **)((int)local_3c + -1);
            } while (local_3c != (int **)0x0);
          }
        }
        iVar6 = iVar6 + 1;
        local_38 = (undefined1 **)((int)local_38 + -1);
        uVar15 = local_38 == (undefined1 **)0x0;
      } while (!(bool)uVar15);
    }
    puVar9 = local_2c;
    *in_FS_OFFSET = uStack_34;
    local_2c = (undefined1 *)0x56237b;
    if (piVar8 != (int *)0x0) {
      local_30 = (int **)0x562363;
      FUN_00414340(apiStack_183c + 0x60a,uStack_34,puVar9);
    }
    local_30 = (int **)0x56236b;
    FUN_00414340(&local_c);
    local_30 = (int **)0x562373;
    FUN_00414340(&local_10);
    return;
  }
  local_c = DAT_0078cd44;
  local_2c = (undefined1 *)0x0;
  local_30 = &local_24;
  uStack_34 = 0x56076c;
  (**(code **)*DAT_0078cd44)(DAT_0078cd44,s_GLOBALINFO_005623dc,s_MASTERBITMAP_005623c4);
  *PTR_DAT_0078765c = 0x2e;
  uStack_34 = 0;
  local_38 = (undefined1 **)0x0;
  local_3c = (int **)0x560794;
  (**(code **)(*local_c + 0x24))(local_c,s_GLOBALINFO_005623dc,s_VERSION_005623f0);
  *(double *)(local_8[0x1e22] + 0x10) = (double)in_ST0;
  *PTR_DAT_0078765c = uStack_34._3_1_;
  local_3c = (int **)0x5607b7;
  iVar6 = FUN_0043b30c(PTR_LAB_00434d90,1);
  local_8[0x1ea0] = iVar6;
  if ((char)local_8[0x1ea1] == '\0') {
    local_3c = (int **)0x560884;
    iVar6 = FUN_004058e0(&DAT_00562400,local_24);
    if (iVar6 < 1) {
      local_3c = (int **)0x56089e;
      FUN_004055e8(&local_24,*(undefined4 *)(local_8[0x1e22] + 8),local_24);
    }
    if (local_24 != (int *)0x0) {
      local_3c = (int **)0x5608ac;
      cVar3 = FUN_0040d7ec(local_24);
      if (cVar3 != '\0') {
        local_3c = (int **)0x5608c1;
        (**(code **)(*(int *)local_8[0x1ea0] + 0x4c))((int *)local_8[0x1ea0],local_24);
      }
    }
  }
  else {
    iVar6 = *(int *)(DAT_0078cde8 + 4);
    if (-1 < iVar6 + -1) {
      uVar15 = iVar6 == 0;
      iVar18 = 0;
      local_38 = (undefined1 **)iVar6;
      do {
        local_3c = (int **)0x560805;
        FUN_0040c810(*(undefined4 *)(*(int *)(DAT_0078cde8 + 8) + iVar18 * 0xc),
                     apiStack_183c + 0x5fb);
        local_3c = (int **)0x560810;
        FUN_004056e8(local_50,local_24);
        if ((bool)uVar15) {
          piVar8 = *(int **)(*(int *)(DAT_0078cde8 + 8) + 8 + iVar18 * 0xc);
          local_3c = (int **)0x560827;
          (**(code **)(*piVar8 + 0x14))(piVar8,0,0);
          local_3c = (int **)0x560841;
          (**(code **)(*(int *)local_8[0x1ea0] + 0x54))
                    ((int *)local_8[0x1ea0],
                     *(undefined4 *)(*(int *)(DAT_0078cde8 + 8) + 8 + iVar18 * 0xc));
          local_3c = (int **)0x56084f;
          FUN_0043b8dc(local_8[0x1ea0]);
          local_3c = (int **)0x560854;
          FUN_00436ed0();
          local_3c = (int **)0x560862;
          FUN_0043b8dc(local_8[0x1ea0]);
          local_3c = (int **)0x560867;
          FUN_004369bc();
          break;
        }
        iVar18 = iVar18 + 1;
        local_38 = (undefined1 **)((int)local_38 + -1);
        uVar15 = local_38 == (undefined1 **)0x0;
      } while (!(bool)uVar15);
    }
  }
  local_3c = (int **)0x5608cf;
  cVar3 = FUN_0043b9c8(local_8[0x1ea0]);
  if (cVar3 != '\a') {
    local_3c = (int **)0x5608e3;
    FUN_0043c8ec(local_8[0x1ea0],7);
    local_3c = (int **)0xff00ff;
    local_40 = (int *)0x5608f6;
    local_40 = (int *)(**(code **)(*(int *)local_8[0x1ea0] + 0x20))();
    local_44 = apiStack_183c + 0x5f7;
    local_48 = (int **)0x560909;
    uVar7 = (**(code **)(*(int *)local_8[0x1ea0] + 0x2c))();
    local_48 = (int **)0x560914;
    FUN_00407b64(0,0,uVar7);
    local_40 = (int *)0x560927;
    FUN_00523bc4(local_8[0x1ea0],apiStack_183c + 0x5f7,0xff);
  }
  local_3c = (int **)0x560937;
  (**(code **)(*(int *)local_8[0x1ea0] + 0x3c))((int *)local_8[0x1ea0],1);
  local_3c = (int **)0x56094a;
  FUN_0043ca54(local_8[0x1ea0],0xff00ff);
  local_3c = (int **)0x56095a;
  (**(code **)(*(int *)local_8[0x1ea0] + 0x6c))((int *)local_8[0x1ea0],0);
  local_3c = (int **)0x560966;
  local_10 = (int *)FUN_0040437c(PTR_PTR_00426744,1);
  local_3c = (int **)0x560973;
  FUN_0042bab0(local_10,1);
  local_3c = (int **)0x56097f;
  piVar8 = (int *)FUN_0040437c(PTR_PTR_00426744,1);
  local_3c = (int **)0x56098c;
  FUN_0042bab0(piVar8,1);
  local_40 = (int *)&LAB_00561ceb;
  local_44 = (int **)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)(apiStack_183c + 0x5fe);
  local_48 = (int **)0x5609a5;
  local_3c = apiStack_183c + 0x60e;
  (**(code **)(*local_c + 0x44))(local_c,local_10);
  local_48 = (int **)0x5609ad;
  iVar6 = (**(code **)(*local_10 + 0x14))();
  if (-1 < iVar6 + -1) {
    iVar18 = 0;
    local_38 = (undefined1 **)iVar6;
    do {
      local_48 = (int **)0x5609cf;
      (**(code **)(*local_10 + 0xc))(local_10,iVar18,apiStack_183c + 0x5f6);
      local_48 = (int **)0x5609dd;
      (**(code **)(*local_c + 0x40))(local_c,apiStack_183c[0x5f6],piVar8);
      local_48 = (int **)0x5609e5;
      puVar9 = (undefined1 *)(**(code **)(*piVar8 + 0x14))();
      if (-1 < (int)(puVar9 + -1)) {
        uVar15 = puVar9 == (undefined1 *)0x0;
        iVar6 = 0;
        local_3c = (int **)puVar9;
        do {
          local_48 = (int **)0x560a07;
          (**(code **)(*local_10 + 0xc))(local_10,iVar18,apiStack_183c + 0x5f5);
          local_48 = (int **)0x560a14;
          FUN_004056e8(apiStack_183c[0x5f5],s_GLOBALINFO_005623dc);
          if ((bool)uVar15) {
            local_48 = (int **)0x560a24;
            (**(code **)(*piVar8 + 0xc))(piVar8,iVar6,apiStack_183c + 0x5f4);
            local_48 = (int **)0x560a31;
            FUN_004056e8(apiStack_183c[0x5f4],s_MASTERBITMAP_005623c4);
            if (!(bool)uVar15) goto LAB_00560a37;
          }
          else {
LAB_00560a37:
            local_48 = (int **)0x0;
            local_4c = &local_24;
            local_50 = (int **)0x560a4b;
            (**(code **)(*piVar8 + 0xc))(piVar8,iVar6,apiStack_183c + 0x5f3);
            local_50 = (int **)apiStack_183c[0x5f3];
            ppiStack_54 = (int **)0x560a5d;
            (**(code **)(*local_10 + 0xc))(local_10,iVar18,apiStack_183c + 0x5f2);
            ppiVar2 = local_50;
            local_50 = (int **)0x560a68;
            (**(code **)*local_c)(local_c,apiStack_183c[0x5f2],ppiVar2);
            if (local_24 != (int *)0x0) {
              cVar3 = (char)*local_24;
              if (cVar3 == '!') {
                local_48 = (int **)&local_2c;
                local_4c = (int **)0x5610e8;
                FUN_0055abd8(1,local_24,&DAT_00562404);
                local_48 = (int **)0x5610f5;
                iVar11 = FUN_004058e0(&DAT_0056242c,local_2c);
                bVar16 = iVar11 < 1;
                if (bVar16) {
                  local_48 = (int **)0x56110b;
                  iVar11 = FUN_004058e0(&DAT_0056243c,local_2c);
                  if (iVar11 < 1) goto LAB_00561ca4;
                }
                piVar12 = (int *)0x0;
                if ((char)local_8[0x1ea1] == '\0') {
                  local_48 = (int **)0x56126d;
                  iVar11 = FUN_004058e0(&DAT_00562400,local_2c);
                  if (iVar11 < 1) {
                    local_48 = (int **)0x561287;
                    FUN_004055e8(&local_2c,*(undefined4 *)(local_8[0x1e22] + 8),local_2c);
                  }
                  local_48 = (int **)0x56128f;
                  cVar3 = FUN_0040d7ec(local_2c);
                  if (cVar3 != '\0') {
                    local_48 = (int **)0x5612a3;
                    piVar12 = (int *)FUN_0043b30c(PTR_LAB_00434d90,1);
                    if (bVar16) {
                      local_48 = (int **)0x5612c4;
                      local_30 = (int **)FUN_004ba078(PTR_PTR_004b84d4,1);
                      local_48 = (int **)0x5612d2;
                      (*(code *)(*local_30)[0x13])(local_30,local_2c);
                      local_48 = (int **)0x5612dc;
                      (**(code **)(*piVar12 + 8))(piVar12,local_30);
                      if (local_8[0x1eaa] < 1) {
                        if ((float10)*(double *)(local_8[0x1e22] + 0x10) <= _DAT_00562444) {
                          local_48 = (int **)0x561330;
                          FUN_004c17ac(piVar12);
                        }
                        else {
                          local_48 = (int **)0x561306;
                          local_48 = (int **)(**(code **)(*piVar12 + 0x20))();
                          local_4c = apiStack_183c + 0x5f7;
                          local_50 = (int **)0x561312;
                          uVar7 = (**(code **)(*piVar12 + 0x2c))();
                          local_50 = (int **)0x56131d;
                          FUN_00407b64(0,0,uVar7);
                          local_48 = (int **)0x561327;
                          FUN_00522c78(piVar12,apiStack_183c + 0x5f7);
                        }
                      }
                      local_48 = (int **)0x561338;
                      FUN_00414340(&local_30);
                    }
                    else {
                      local_48 = (int **)0x5612b3;
                      (**(code **)(*piVar12 + 0x4c))(piVar12,local_2c);
                    }
                  }
                }
                else {
                  iVar11 = *(int *)(DAT_0078cde8 + 4);
                  if (-1 < iVar11 + -1) {
                    uVar15 = iVar11 == 0;
                    local_20 = (undefined1 *)0x0;
                    do {
                      local_48 = (int **)0x56115b;
                      FUN_0040c810(*(undefined4 *)(*(int *)(DAT_0078cde8 + 8) + (int)local_20 * 0xc)
                                   ,apiStack_183c + 0x5d3);
                      local_48 = (int **)0x561169;
                      FUN_004056e8(apiStack_183c[0x5d3],local_2c);
                      if ((bool)uVar15) {
                        local_48 = (int **)0x56117b;
                        piVar12 = (int *)FUN_0043b30c(PTR_LAB_00434d90,1);
                        piVar1 = *(int **)(*(int *)(DAT_0078cde8 + 8) + 8 + (int)local_20 * 0xc);
                        local_48 = (int **)0x561199;
                        (**(code **)(*piVar1 + 0x14))(piVar1,0,0);
                        if (bVar16) {
                          local_48 = (int **)0x5611c8;
                          local_30 = (int **)FUN_004ba078(PTR_PTR_004b84d4,1);
                          local_48 = (int **)0x5611e6;
                          (*(code *)(*local_30)[0x15])
                                    (local_30,*(undefined4 *)
                                               (*(int *)(DAT_0078cde8 + 8) + 8 + (int)local_20 * 0xc
                                               ));
                          local_48 = (int **)0x5611f0;
                          (**(code **)(*piVar12 + 8))(piVar12,local_30);
                          if (local_8[0x1eaa] < 1) {
                            if ((float10)*(double *)(local_8[0x1e22] + 0x10) <= _DAT_00562444) {
                              local_48 = (int **)0x561244;
                              FUN_004c17ac(piVar12);
                            }
                            else {
                              local_48 = (int **)0x56121a;
                              local_48 = (int **)(**(code **)(*piVar12 + 0x20))();
                              local_4c = apiStack_183c + 0x5f7;
                              local_50 = (int **)0x561226;
                              uVar7 = (**(code **)(*piVar12 + 0x2c))();
                              local_50 = (int **)0x561231;
                              FUN_00407b64(0,0,uVar7);
                              local_48 = (int **)0x56123b;
                              FUN_00522c78(piVar12,apiStack_183c + 0x5f7);
                            }
                          }
                          local_48 = (int **)0x56124c;
                          FUN_00414340(&local_30);
                        }
                        else {
                          local_48 = (int **)0x5611b7;
                          (**(code **)(*piVar12 + 0x54))
                                    (piVar12,*(undefined4 *)
                                              (*(int *)(DAT_0078cde8 + 8) + 8 + (int)local_20 * 0xc)
                                    );
                        }
                        break;
                      }
                      local_20 = local_20 + 1;
                      iVar11 = iVar11 + -1;
                      uVar15 = iVar11 == 0;
                    } while (!(bool)uVar15);
                  }
                }
                if (piVar12 != (int *)0x0) {
                  local_48 = (int **)0x561347;
                  iVar11 = (**(code **)(*piVar12 + 0x2c))();
                  if (0 < iVar11) {
                    local_48 = (int **)0x56135d;
                    local_20 = (undefined1 *)FUN_00406858(local_8[0x1e23]);
                    local_48 = (int **)((int)local_20 + 1);
                    local_4c = (int **)0x56137d;
                    FUN_00406a34(local_8 + 0x1e23,PTR_DAT_004b5eb0,1);
                    local_40 = (int *)(local_8[0x1e23] + (int)local_20 * 0x38);
                    local_4c = (int **)&LAB_0056165c;
                    local_50 = (int **)*in_FS_OFFSET;
                    *in_FS_OFFSET = (int)(apiStack_183c + 0x5fb);
                    *local_40 = (int)piVar12;
                    ppiStack_54 = (int **)0x5613b6;
                    local_48 = apiStack_183c + 0x60e;
                    FUN_0043b8dc(*local_40);
                    ppiStack_54 = (int **)0x5613bb;
                    FUN_00436ed0();
                    ppiStack_54 = (int **)0x5613c5;
                    FUN_0043b8dc(*local_40);
                    ppiStack_54 = (int **)0x5613ca;
                    FUN_004369bc();
                    ppiStack_54 = (int **)0x5613dc;
                    uVar7 = FUN_0055d480(4,local_24,&DAT_00562404);
                    ppiStack_54 = (int **)0x5613e6;
                    iVar11 = FUN_0043da8c(uVar7,4);
                    *(undefined *)(local_40 + 9) = PTR_DAT_00786c28[iVar11];
                    ppiStack_54 = (int **)0x5613ff;
                    cVar3 = FUN_0043b9c8(*local_40);
                    if (cVar3 != '\a') {
                      ppiStack_54 = (int **)0x56140f;
                      FUN_0043c8ec(*local_40,7);
                      ppiStack_54 = (int **)0xff00ff;
                      ppiStack_58 = (int **)0x56141e;
                      ppiStack_58 = (int **)(**(code **)(*(int *)*local_40 + 0x20))();
                      ppiStack_5c = apiStack_183c + 0x5f7;
                      apiStack_183c[0x5f7] = (int *)0x56142d;
                      uVar7 = (**(code **)(*(int *)*local_40 + 0x2c))();
                      apiStack_183c[0x5f7] = (int *)0x561438;
                      FUN_00407b64(0,0,uVar7);
                      ppiStack_58 = (int **)0x561447;
                      FUN_00523bc4(*local_40,apiStack_183c + 0x5f7,0xff);
                    }
                    *in_FS_OFFSET = (int)local_50;
                    local_48 = (int **)0x561ca4;
                    local_4c = (int **)0x561465;
                    (**(code **)(*piVar8 + 0xc))(piVar8,iVar6,apiStack_183c + 0x5d2);
                    local_4c = (int **)0x561476;
                    FUN_00405330(local_40 + 2,apiStack_183c[0x5d2]);
                    local_4c = (int **)0x561487;
                    (**(code **)(*local_10 + 0xc))(local_10,iVar18,apiStack_183c + 0x5d1);
                    local_4c = (int **)0x561498;
                    FUN_00405330(local_40 + 1,apiStack_183c[0x5d1]);
                    local_40[10] = (int)local_8;
                    local_4c = (int **)0x5614b3;
                    uVar4 = FUN_0055d480(2,local_24,&DAT_00562404);
                    *(undefined2 *)(local_40 + 7) = uVar4;
                    local_4c = (int **)0x5614cc;
                    uVar4 = FUN_0055d480(3,local_24,&DAT_00562404);
                    *(undefined2 *)((int)local_40 + 0x1e) = uVar4;
                    local_4c = (int **)0x5614dd;
                    local_4c = (int **)(**(code **)(*(int *)*local_40 + 0x20))();
                    local_50 = apiStack_183c + 0x5f7;
                    ppiStack_54 = (int **)0x5614ec;
                    uVar7 = (**(code **)(*(int *)*local_40 + 0x2c))();
                    ppiStack_54 = (int **)0x5614f7;
                    FUN_00407b64(0,0,uVar7);
                    puVar13 = local_40 + (uint)bVar17 * -2 + 4;
                    local_40[3] = (int)apiStack_183c[0x5f7];
                    *puVar13 = apiStack_183c[(uint)bVar17 * -2 + 0x5f8];
                    puVar13[(uint)bVar17 * -2 + 1] =
                         apiStack_183c[(uint)bVar17 * -2 + (uint)bVar17 * -2 + 0x5f9];
                    (puVar13 + (uint)bVar17 * -2 + 1)[(uint)bVar17 * -2 + 1] =
                         (apiStack_183c + (uint)bVar17 * -2 + (uint)bVar17 * -2 + 0x5f9)
                         [(uint)bVar17 * -2 + 1];
                    local_4c = (int **)0x561511;
                    iVar6 = FUN_0055ad5c(local_24,&DAT_00562404);
                    if (iVar6 < 5) {
                      local_44 = (int **)(local_8[0x1e23] + (int)local_20 * 0x38);
                      local_4c = (int **)0x5615a2;
                      iVar6 = FUN_0055aa54((int)local_44 + 0xc,0);
                      *(short *)((int)local_44 + 0x2c) =
                           (short)(iVar6 / (*(short *)((int)local_44 + 0x1c) * 3));
                      local_4c = (int **)0x5615c5;
                      iVar6 = FUN_0055aa68((int)local_44 + 0xc,0);
                      *(short *)((int)local_44 + 0x2e) =
                           (short)(iVar6 / ((*(short *)((int)local_44 + 0x1e) + 1) * 3));
                      *(undefined2 *)((int)local_44 + 0x30) = *(undefined2 *)((int)local_44 + 0x2c);
                      *(undefined2 *)((int)local_44 + 0x32) = *(undefined2 *)((int)local_44 + 0x2e);
                    }
                    else {
                      local_4c = (int **)0x561528;
                      uVar4 = FUN_0055d480(5,local_24,&DAT_00562404);
                      *(undefined2 *)(local_40 + 0xb) = uVar4;
                      local_4c = (int **)0x561541;
                      uVar4 = FUN_0055d480(6,local_24,&DAT_00562404);
                      *(undefined2 *)((int)local_40 + 0x2e) = uVar4;
                      local_4c = (int **)0x56155a;
                      uVar4 = FUN_0055d480(7,local_24,&DAT_00562404);
                      *(undefined2 *)(local_40 + 0xc) = uVar4;
                      local_4c = (int **)0x561573;
                      uVar4 = FUN_0055d480(8,local_24,&DAT_00562404);
                      *(undefined2 *)((int)local_40 + 0x32) = uVar4;
                    }
                    local_4c = (int **)0x561605;
                    iVar6 = FUN_0055ad5c(local_24,&DAT_00562404);
                    if (iVar6 < 9) {
                      *(undefined2 *)((int)local_40 + 0x22) = 1;
                    }
                    else {
                      local_4c = (int **)0x56161c;
                      uVar4 = FUN_0055d480(9,local_24,&DAT_00562404);
                      *(undefined2 *)((int)local_40 + 0x22) = uVar4;
                    }
                    if (*(char *)(local_40 + 9) == '\0') {
                      local_4c = (int **)0x561655;
                      uVar7 = FUN_0055d570(local_8,local_8[0x1e23] + (int)local_20 * 0x38);
                      local_40[0xd] = uVar7;
                    }
                    return;
                  }
                }
              }
              else if (cVar3 == '@') {
                local_48 = (int **)0x560c37;
                local_20 = (undefined1 *)FUN_00406858(local_8[0x1e23]);
                local_48 = (int **)(local_20 + 1);
                local_4c = (int **)0x560c57;
                FUN_00406a34(local_8 + 0x1e23,PTR_DAT_004b5eb0,1);
                iVar11 = local_8[0x1e23] + (int)local_20 * 0x38;
                local_48 = (int **)0x560c81;
                (**(code **)(*piVar8 + 0xc))(piVar8,iVar6,apiStack_183c + 0x5e9);
                local_48 = (int **)0x560c8f;
                FUN_00405330(iVar11 + 8,apiStack_183c[0x5e9]);
                local_48 = (int **)0x560ca0;
                (**(code **)(*local_10 + 0xc))(local_10,iVar18,apiStack_183c + 0x5e8);
                local_48 = (int **)0x560cae;
                FUN_00405330(iVar11 + 4,apiStack_183c[0x5e8]);
                *(int **)(iVar11 + 0x28) = local_8;
                *(undefined1 *)(iVar11 + 0x24) = 2;
                local_48 = apiStack_183c + 0x5e7;
                local_4c = (int **)0x560cd1;
                FUN_004057fc(local_24,0x11,4);
                local_48 = (int **)0x560cdc;
                local_48 = (int **)FUN_0040d214(apiStack_183c[0x5e7]);
                local_4c = apiStack_183c + 0x5f7;
                local_50 = apiStack_183c + 0x5e6;
                ppiStack_54 = (int **)0x560cfa;
                FUN_004057fc(local_24,0xc,4);
                local_50 = (int **)0x560d05;
                local_50 = (int **)FUN_0040d214(apiStack_183c[0x5e6]);
                ppiStack_54 = apiStack_183c + 0x5e5;
                ppiStack_58 = (int **)0x560d1f;
                FUN_004057fc(local_24,7,4);
                ppiStack_54 = (int **)0x560d2a;
                ppiStack_54 = (int **)FUN_0040d214(apiStack_183c[0x5e5]);
                ppiStack_58 = apiStack_183c + 0x5e4;
                ppiStack_5c = (int **)0x560d44;
                FUN_004057fc(local_24,2,4);
                ppiStack_58 = (int **)0x560d4f;
                uVar7 = FUN_0040d214(apiStack_183c[0x5e4]);
                ppiVar2 = local_50;
                local_50 = (int **)0x560d56;
                FUN_00407b64(uVar7,ppiStack_54,ppiVar2);
                puVar13 = (undefined4 *)(iVar11 + 0x10 + (uint)bVar17 * -8);
                *(int **)(iVar11 + 0xc) = apiStack_183c[0x5f7];
                puVar14 = puVar13 + (uint)bVar17 * -2 + 1;
                *puVar13 = apiStack_183c[(uint)bVar17 * -2 + 0x5f8];
                *puVar14 = apiStack_183c[(uint)bVar17 * -2 + (uint)bVar17 * -2 + 0x5f9];
                puVar14[(uint)bVar17 * -2 + 1] =
                     (apiStack_183c + (uint)bVar17 * -2 + (uint)bVar17 * -2 + 0x5f9)
                     [(uint)bVar17 * -2 + 1];
                local_48 = apiStack_183c + 0x5e3;
                local_4c = (int **)0x560d79;
                FUN_004057fc(local_24,0x16,1);
                local_48 = (int **)0x560d84;
                uVar4 = FUN_0040d214(apiStack_183c[0x5e3]);
                *(undefined2 *)(iVar11 + 0x1c) = uVar4;
                local_48 = apiStack_183c + 0x5e2;
                local_4c = (int **)0x560da1;
                FUN_004057fc(local_24,0x18,1);
                local_48 = (int **)0x560dac;
                uVar4 = FUN_0040d214(apiStack_183c[0x5e2]);
                *(undefined2 *)(iVar11 + 0x1e) = uVar4;
              }
              else if (cVar3 == '^') {
                local_48 = (int **)0x560dc3;
                local_20 = (undefined1 *)FUN_00406858(local_8[0x1e23]);
                local_48 = (int **)(local_20 + 1);
                local_4c = (int **)0x560de3;
                FUN_00406a34(local_8 + 0x1e23,PTR_DAT_004b5eb0,1);
                puVar9 = local_20;
                iVar10 = (int)local_20 * 7;
                iVar11 = local_8[0x1e23] + (int)local_20 * 0x38;
                local_48 = (int **)0x560e0d;
                (**(code **)(*piVar8 + 0xc))(piVar8,iVar6,apiStack_183c + 0x5e1);
                local_48 = (int **)0x560e1b;
                FUN_00405330(iVar11 + 8,apiStack_183c[0x5e1]);
                local_48 = (int **)0x560e2c;
                (**(code **)(*local_10 + 0xc))(local_10,iVar18,apiStack_183c + 0x5e0);
                local_48 = (int **)0x560e3a;
                FUN_00405330(iVar11 + 4,apiStack_183c[0x5e0]);
                *(int **)(iVar11 + 0x28) = local_8;
                *(undefined1 *)(iVar11 + 0x24) = 0;
                local_48 = apiStack_183c + 0x5df;
                local_4c = (int **)0x560e5d;
                FUN_004057fc(local_24,0x11,4);
                local_48 = (int **)0x560e68;
                local_48 = (int **)FUN_0040d214(apiStack_183c[0x5df]);
                local_4c = apiStack_183c + 0x5f7;
                local_50 = apiStack_183c + 0x5de;
                ppiStack_54 = (int **)0x560e86;
                FUN_004057fc(local_24,0xc,4);
                local_50 = (int **)0x560e91;
                local_50 = (int **)FUN_0040d214(apiStack_183c[0x5de]);
                ppiStack_54 = apiStack_183c + 0x5dd;
                ppiStack_58 = (int **)0x560eab;
                FUN_004057fc(local_24,7,4);
                ppiStack_54 = (int **)0x560eb6;
                ppiStack_54 = (int **)FUN_0040d214(apiStack_183c[0x5dd]);
                ppiStack_58 = apiStack_183c + 0x5dc;
                ppiStack_5c = (int **)0x560ed0;
                FUN_004057fc(local_24,2,4);
                ppiStack_58 = (int **)0x560edb;
                uVar7 = FUN_0040d214(apiStack_183c[0x5dc]);
                ppiVar2 = local_50;
                local_50 = (int **)0x560ee2;
                FUN_00407b64(uVar7,ppiStack_54,ppiVar2);
                local_48 = (int **)iVar10;
                puVar13 = (undefined4 *)(iVar11 + 0x10 + (uint)bVar17 * -8);
                *(int **)(iVar11 + 0xc) = apiStack_183c[0x5f7];
                puVar14 = puVar13 + (uint)bVar17 * -2 + 1;
                *puVar13 = apiStack_183c[(uint)bVar17 * -2 + 0x5f8];
                *puVar14 = apiStack_183c[(uint)bVar17 * -2 + (uint)bVar17 * -2 + 0x5f9];
                puVar14[(uint)bVar17 * -2 + 1] =
                     (apiStack_183c + (uint)bVar17 * -2 + (uint)bVar17 * -2 + 0x5f9)
                     [(uint)bVar17 * -2 + 1];
                local_48 = apiStack_183c + 0x5db;
                local_4c = (int **)0x560f07;
                FUN_004057fc(local_24,0x16,4);
                local_48 = (int **)0x560f12;
                uVar4 = FUN_0040d214(apiStack_183c[0x5db]);
                *(undefined2 *)(iVar11 + 0x2c) = uVar4;
                local_48 = apiStack_183c + 0x5da;
                local_4c = (int **)0x560f2f;
                FUN_004057fc(local_24,0x1b,4);
                local_48 = (int **)0x560f3a;
                uVar4 = FUN_0040d214(apiStack_183c[0x5da]);
                *(undefined2 *)(iVar11 + 0x2e) = uVar4;
                local_48 = apiStack_183c + 0x5d9;
                local_4c = (int **)0x560f57;
                FUN_004057fc(local_24,0x20,4);
                local_48 = (int **)0x560f62;
                uVar4 = FUN_0040d214(apiStack_183c[0x5d9]);
                *(undefined2 *)(iVar11 + 0x30) = uVar4;
                local_48 = apiStack_183c + 0x5d8;
                local_4c = (int **)0x560f7f;
                FUN_004057fc(local_24,0x25,4);
                local_48 = (int **)0x560f8a;
                uVar4 = FUN_0040d214(apiStack_183c[0x5d8]);
                *(undefined2 *)(iVar11 + 0x32) = uVar4;
                local_48 = apiStack_183c + 0x5d7;
                local_4c = (int **)0x560fa7;
                FUN_004057fc(local_24,0x2a,1);
                local_48 = (int **)0x560fb2;
                uVar4 = FUN_0040d214(apiStack_183c[0x5d7]);
                *(undefined2 *)(iVar11 + 0x1c) = uVar4;
                local_48 = apiStack_183c + 0x5d6;
                local_4c = (int **)0x560fcf;
                FUN_004057fc(local_24,0x2c,1);
                local_48 = (int **)0x560fda;
                uVar4 = FUN_0040d214(apiStack_183c[0x5d6]);
                *(undefined2 *)(iVar11 + 0x1e) = uVar4;
                local_48 = apiStack_183c + 0x5d5;
                local_4c = (int **)0x560ff7;
                FUN_004057fc(local_24,0x2e,1);
                local_48 = (int **)0x561002;
                uVar4 = FUN_0040d214(apiStack_183c[0x5d5]);
                *(undefined2 *)(iVar11 + 0x22) = uVar4;
                local_48 = apiStack_183c + 0x5d4;
                local_4c = (int **)0x56101f;
                FUN_004057fc(local_24,0x30,1);
                local_48 = (int **)0x56102a;
                uVar4 = FUN_0040d214(apiStack_183c[0x5d4]);
                *(undefined2 *)(iVar11 + 0x20) = uVar4;
                if ((int)*(short *)(iVar11 + 0x2c) + (int)*(short *)(iVar11 + 0x2e) +
                    (int)*(short *)(iVar11 + 0x30) + (int)*(short *)(iVar11 + 0x32) == 0) {
                  if (*(short *)(iVar11 + 0x20) == 0) {
                    local_48 = (int **)0x56107b;
                    iVar10 = FUN_0055aa54(iVar11 + 0xc,0);
                    *(short *)(iVar11 + 0x2c) = (short)(iVar10 / (*(short *)(iVar11 + 0x1c) * 3));
                    local_48 = (int **)0x561095;
                    iVar10 = FUN_0055aa68(iVar11 + 0xc,0);
                    *(short *)(iVar11 + 0x2e) =
                         (short)(iVar10 / ((*(short *)(iVar11 + 0x1e) + 1) * 3));
                    *(undefined2 *)(iVar11 + 0x30) = *(undefined2 *)(iVar11 + 0x2c);
                    *(undefined2 *)(iVar11 + 0x32) = *(undefined2 *)(iVar11 + 0x2e);
                  }
                  else {
                    *(undefined2 *)(iVar11 + 0x2c) = *(undefined2 *)(iVar11 + 0x20);
                    *(undefined2 *)(iVar11 + 0x2e) = *(undefined2 *)(iVar11 + 0x20);
                    *(undefined2 *)(iVar11 + 0x30) = *(undefined2 *)(iVar11 + 0x20);
                    *(undefined2 *)(iVar11 + 0x32) = *(undefined2 *)(iVar11 + 0x20);
                  }
                }
                local_48 = (int **)0x5610ca;
                uVar7 = FUN_0055d570(local_8,local_8[0x1e23] + (int)puVar9 * 0x38);
                *(undefined4 *)(iVar11 + 0x34) = uVar7;
              }
              else if (cVar3 == '~') {
                local_48 = (int **)0x560aa5;
                local_20 = (undefined1 *)FUN_00406858(local_8[0x1e23]);
                local_48 = (int **)(local_20 + 1);
                local_4c = (int **)0x560ac5;
                FUN_00406a34(local_8 + 0x1e23,PTR_DAT_004b5eb0,1);
                iVar11 = local_8[0x1e23] + (int)local_20 * 0x38;
                local_48 = (int **)0x560aec;
                (**(code **)(*piVar8 + 0xc))(piVar8,iVar6,apiStack_183c + 0x5f1);
                local_48 = (int **)0x560af7;
                FUN_00405330(iVar11 + 8,apiStack_183c[0x5f1]);
                local_48 = (int **)0x560b05;
                (**(code **)(*local_10 + 0xc))(local_10,iVar18,apiStack_183c + 0x5f0);
                local_48 = (int **)0x560b10;
                FUN_00405330(iVar11 + 4,apiStack_183c[0x5f0]);
                *(int **)(iVar11 + 0x28) = local_8;
                *(undefined1 *)(iVar11 + 0x24) = 1;
                local_48 = apiStack_183c + 0x5ef;
                local_4c = (int **)0x560b30;
                FUN_004057fc(local_24,0x11,4);
                local_48 = (int **)0x560b38;
                local_48 = (int **)FUN_0040d214(apiStack_183c[0x5ef]);
                local_4c = apiStack_183c + 0x5f7;
                local_50 = apiStack_183c + 0x5ee;
                ppiStack_54 = (int **)0x560b53;
                FUN_004057fc(local_24,0xc,4);
                local_50 = (int **)0x560b5b;
                local_50 = (int **)FUN_0040d214(apiStack_183c[0x5ee]);
                ppiStack_54 = apiStack_183c + 0x5ed;
                ppiStack_58 = (int **)0x560b75;
                FUN_004057fc(local_24,7,4);
                ppiStack_54 = (int **)0x560b80;
                ppiStack_54 = (int **)FUN_0040d214(apiStack_183c[0x5ed]);
                ppiStack_58 = apiStack_183c + 0x5ec;
                ppiStack_5c = (int **)0x560b9a;
                FUN_004057fc(local_24,2,4);
                ppiStack_58 = (int **)0x560ba5;
                uVar7 = FUN_0040d214(apiStack_183c[0x5ec]);
                ppiVar2 = local_50;
                local_50 = (int **)0x560bac;
                FUN_00407b64(uVar7,ppiStack_54,ppiVar2);
                puVar13 = (undefined4 *)(iVar11 + 0x10 + (uint)bVar17 * -8);
                *(int **)(iVar11 + 0xc) = apiStack_183c[0x5f7];
                puVar14 = puVar13 + (uint)bVar17 * -2 + 1;
                *puVar13 = apiStack_183c[(uint)bVar17 * -2 + 0x5f8];
                *puVar14 = apiStack_183c[(uint)bVar17 * -2 + (uint)bVar17 * -2 + 0x5f9];
                puVar14[(uint)bVar17 * -2 + 1] =
                     (apiStack_183c + (uint)bVar17 * -2 + (uint)bVar17 * -2 + 0x5f9)
                     [(uint)bVar17 * -2 + 1];
                *(undefined2 *)(iVar11 + 0x1c) = 1;
                local_48 = apiStack_183c + 0x5eb;
                local_4c = (int **)0x560bd5;
                FUN_004057fc(local_24,0x16,2);
                local_48 = (int **)0x560be0;
                uVar4 = FUN_0040d214(apiStack_183c[0x5eb]);
                *(undefined2 *)(iVar11 + 0x22) = uVar4;
                local_48 = (int **)0x560bec;
                iVar10 = FUN_0040559c(local_24);
                if (iVar10 < 0x19) {
                  *(undefined2 *)(iVar11 + 0x1e) = 0;
                }
                else {
                  local_48 = apiStack_183c + 0x5ea;
                  local_4c = (int **)0x560c0a;
                  FUN_004057fc(local_24,0x19,1);
                  local_48 = (int **)0x560c15;
                  uVar4 = FUN_0040d214(apiStack_183c[0x5ea]);
                  *(undefined2 *)(iVar11 + 0x1e) = uVar4;
                }
              }
              else {
                local_48 = (int **)0x561673;
                iVar11 = FUN_004058e0(&DAT_00562458,local_24);
                bVar16 = iVar11 == 0;
                if (iVar11 < 1) {
                  local_48 = (int **)0x561943;
                  FUN_0040c978(local_24,apiStack_183c + 0x5cc);
                  local_48 = (int **)0x561951;
                  FUN_00405374(&local_24,apiStack_183c[0x5cc]);
                  local_48 = (int **)0x56195e;
                  iVar11 = FUN_004058e0(&DAT_0056242c,local_24);
                  if (0 < iVar11) {
                    piVar12 = (int *)0x0;
                    if ((char)local_8[0x1ea1] == '\0') {
                      local_48 = (int **)0x561a19;
                      iVar11 = FUN_004058e0(&DAT_00562400,local_24);
                      if (iVar11 < 1) {
                        local_48 = (int **)0x561a33;
                        FUN_004055e8(&local_24,*(undefined4 *)(local_8[0x1e22] + 8),local_24);
                      }
                      local_48 = (int **)0x561a3b;
                      cVar3 = FUN_0040d7ec(local_24);
                      if (cVar3 != '\0') {
                        local_48 = (int **)0x561a4b;
                        piVar12 = (int *)FUN_0043b30c(PTR_LAB_00434d90,1);
                        local_48 = (int **)0x561a57;
                        (**(code **)(*piVar12 + 0x4c))(piVar12,local_24);
                      }
                    }
                    else {
                      iVar11 = *(int *)(DAT_0078cde8 + 4);
                      if (-1 < iVar11 + -1) {
                        uVar15 = iVar11 == 0;
                        local_20 = (undefined1 *)0x0;
                        do {
                          local_48 = (int **)0x5619ae;
                          FUN_0040c810(*(undefined4 *)
                                        (*(int *)(DAT_0078cde8 + 8) + (int)local_20 * 0xc),
                                       apiStack_183c + 0x5cb);
                          local_48 = (int **)0x5619bc;
                          FUN_004056e8(apiStack_183c[0x5cb],local_24);
                          if ((bool)uVar15) {
                            local_48 = (int **)0x5619ca;
                            piVar12 = (int *)FUN_0043b30c(PTR_LAB_00434d90,1);
                            piVar1 = *(int **)(*(int *)(DAT_0078cde8 + 8) + 8 + (int)local_20 * 0xc)
                            ;
                            local_48 = (int **)0x5619e8;
                            (**(code **)(*piVar1 + 0x14))(piVar1,0,0);
                            local_48 = (int **)0x561a02;
                            (**(code **)(*piVar12 + 0x54))
                                      (piVar12,*(undefined4 *)
                                                (*(int *)(DAT_0078cde8 + 8) + 8 +
                                                (int)local_20 * 0xc));
                            break;
                          }
                          local_20 = local_20 + 1;
                          iVar11 = iVar11 + -1;
                          uVar15 = iVar11 == 0;
                        } while (!(bool)uVar15);
                      }
                    }
                    if (piVar12 != (int *)0x0) {
                      local_48 = (int **)0x561a66;
                      iVar11 = (**(code **)(*piVar12 + 0x2c))();
                      if (0 < iVar11) {
                        local_48 = (int **)0x561a7c;
                        iVar11 = FUN_00406858(local_8[0x1e23]);
                        local_48 = (int **)(iVar11 + 1);
                        local_4c = (int **)0x561a9c;
                        local_20 = (undefined1 *)local_48;
                        FUN_00406a34(local_8 + 0x1e23,PTR_DAT_004b5eb0,1);
                        puVar13 = (undefined4 *)(local_8[0x1e23] + -0x38 + (int)local_20 * 0x38);
                        *puVar13 = piVar12;
                        local_48 = (int **)0x561ac8;
                        FUN_0043b8dc(*puVar13);
                        local_48 = (int **)0x561acd;
                        FUN_00436ed0();
                        uVar7 = *local_48;
                        local_48 = (int **)0x561ad7;
                        FUN_0043b8dc(uVar7);
                        local_48 = (int **)0x561adc;
                        FUN_004369bc();
                        iVar11 = (int)local_48 + 8;
                        local_48 = (int **)0x561ae7;
                        FUN_004052dc(iVar11);
                        iVar11 = (int)local_48 + 4;
                        local_48 = (int **)0x561af2;
                        FUN_004052dc(iVar11);
                        *(int **)((int)local_48 + 0x28) = local_8;
                        local_4c = (int **)&LAB_00561c9a;
                        local_50 = (int **)*in_FS_OFFSET;
                        *in_FS_OFFSET = (int)(apiStack_183c + 0x5fb);
                        ppiStack_54 = (int **)0x561b13;
                        local_48 = apiStack_183c + 0x60e;
                        cVar3 = FUN_0043b9c8(0);
                        if (cVar3 != '\a') {
                          ppiStack_54 = (int **)0x561b23;
                          FUN_0043c8ec(*local_48,7);
                          ppiStack_54 = (int **)0xff00ff;
                          ppiStack_58 = (int **)0x561b32;
                          ppiStack_58 = (int **)(**(code **)(**local_48 + 0x20))();
                          ppiStack_5c = apiStack_183c + 0x5f7;
                          apiStack_183c[0x5f7] = (int *)0x561b41;
                          uVar7 = (**(code **)(**local_48 + 0x2c))();
                          apiStack_183c[0x5f7] = (int *)0x561b4c;
                          FUN_00407b64(0,0,uVar7);
                          ppiStack_58 = (int **)0x561b5b;
                          FUN_00523bc4(*local_48,apiStack_183c + 0x5f7,0xff);
                        }
                        *in_FS_OFFSET = (int)local_50;
                        local_48 = (int **)0x561ca4;
                        local_4c = (int **)0x561b79;
                        (**(code **)(*piVar8 + 0xc))(piVar8,iVar6,apiStack_183c + 0x5c9);
                        local_4c = (int **)0x561b8a;
                        FUN_0040c810(apiStack_183c[0x5c9],apiStack_183c + 0x5ca);
                        local_4c = (int **)0x561b9b;
                        FUN_00405330(local_48 + 2,apiStack_183c[0x5ca]);
                        local_4c = (int **)0x561bac;
                        (**(code **)(*local_10 + 0xc))(local_10,iVar18,apiStack_183c + 0x5c7);
                        local_4c = (int **)0x561bbd;
                        FUN_0040c810(apiStack_183c[0x5c7],apiStack_183c + 0x5c8);
                        local_4c = (int **)0x561bce;
                        FUN_00405330(local_48 + 1,apiStack_183c[0x5c8]);
                        *(undefined2 *)((int)local_48 + 0x1e) = 1;
                        *(undefined2 *)(local_48 + 7) = 3;
                        local_4c = (int **)0x561bea;
                        local_4c = (int **)(**(code **)(**local_48 + 0x20))();
                        local_50 = apiStack_183c + 0x5f7;
                        ppiStack_54 = (int **)0x561bf9;
                        uVar7 = (**(code **)(**local_48 + 0x2c))();
                        ppiStack_54 = (int **)0x561c04;
                        FUN_00407b64(0,0,uVar7);
                        puVar13 = local_48 + (uint)bVar17 * -2 + 4;
                        local_48[3] = apiStack_183c[0x5f7];
                        *puVar13 = apiStack_183c[(uint)bVar17 * -2 + 0x5f8];
                        puVar13[(uint)bVar17 * -2 + 1] =
                             apiStack_183c[(uint)bVar17 * -2 + (uint)bVar17 * -2 + 0x5f9];
                        (puVar13 + (uint)bVar17 * -2 + 1)[(uint)bVar17 * -2 + 1] =
                             (apiStack_183c + (uint)bVar17 * -2 + (uint)bVar17 * -2 + 0x5f9)
                             [(uint)bVar17 * -2 + 1];
                        local_4c = (int **)0x561c1e;
                        iVar6 = FUN_0055aa54(local_48 + 3,0);
                        *(short *)(local_48 + 0xb) = (short)(iVar6 / (*(short *)(local_48 + 7) * 3))
                        ;
                        local_4c = (int **)0x561c41;
                        iVar6 = FUN_0055aa68(local_48 + 3,0);
                        *(short *)((int)local_48 + 0x2e) =
                             (short)(iVar6 / ((*(short *)((int)local_48 + 0x1e) + 1) * 3));
                        *(undefined2 *)(local_48 + 0xc) = *(undefined2 *)(local_48 + 0xb);
                        *(undefined2 *)((int)local_48 + 0x32) =
                             *(undefined2 *)((int)local_48 + 0x2e);
                        local_4c = (int **)0x561c93;
                        uVar7 = FUN_0055d570(local_8,local_8[0x1e23] + -0x38 + (int)local_20 * 0x38)
                        ;
                        local_48[0xd] = (int *)uVar7;
                        return;
                      }
                    }
                  }
                }
                else {
                  local_48 = (int **)0x561688;
                  FUN_004056e8(local_24,&DAT_00562458);
                  if (!bVar16) {
                    local_48 = (int **)0x56169c;
                    iVar11 = FUN_00406858(local_8[0x1e23]);
                    local_48 = (int **)(iVar11 + 1);
                    local_4c = (int **)0x5616bc;
                    local_20 = (undefined1 *)local_48;
                    FUN_00406a34(local_8 + 0x1e23,PTR_DAT_004b5eb0,1);
                    iVar11 = local_8[0x1e23] + -0x38 + (int)local_20 * 0x38;
                    local_48 = (int **)0x5616e7;
                    (**(code **)(*piVar8 + 0xc))(piVar8,iVar6,apiStack_183c + 0x5cf);
                    local_48 = (int **)0x5616f8;
                    FUN_0040c810(apiStack_183c[0x5cf],apiStack_183c + 0x5d0);
                    local_48 = (int **)0x561706;
                    FUN_00405330(iVar11 + 8,apiStack_183c[0x5d0]);
                    local_48 = (int **)0x561717;
                    (**(code **)(*local_10 + 0xc))(local_10,iVar18,apiStack_183c + 0x5cd);
                    local_48 = (int **)0x561728;
                    FUN_0040c810(apiStack_183c[0x5cd],apiStack_183c + 0x5ce);
                    local_48 = (int **)0x561736;
                    FUN_00405330(iVar11 + 4,apiStack_183c[0x5ce]);
                    *(int **)(iVar11 + 0x28) = local_8;
                    local_48 = (int **)&local_28;
                    local_4c = (int **)0x561752;
                    FUN_0055abd8(2,local_24,&DAT_0056245c);
                    local_48 = (int **)0x561764;
                    local_48 = (int **)FUN_0055d480(4,local_28,&DAT_0056247c);
                    local_4c = apiStack_183c + 0x5f7;
                    local_50 = (int **)0x56177b;
                    local_50 = (int **)FUN_0055d480(3,local_28,&DAT_0056247c);
                    ppiStack_54 = (int **)0x56178e;
                    ppiStack_54 = (int **)FUN_0055d480(2,local_28,&DAT_0056247c);
                    ppiStack_58 = (int **)0x5617a1;
                    uVar7 = FUN_0055d480(1,local_28,&DAT_0056249c);
                    ppiVar2 = local_50;
                    local_50 = (int **)0x5617a8;
                    FUN_00407b64(uVar7,ppiStack_54,ppiVar2);
                    puVar13 = (undefined4 *)(iVar11 + 0x10 + (uint)bVar17 * -8);
                    *(int **)(iVar11 + 0xc) = apiStack_183c[0x5f7];
                    puVar14 = puVar13 + (uint)bVar17 * -2 + 1;
                    *puVar13 = apiStack_183c[(uint)bVar17 * -2 + 0x5f8];
                    *puVar14 = apiStack_183c[(uint)bVar17 * -2 + (uint)bVar17 * -2 + 0x5f9];
                    puVar14[(uint)bVar17 * -2 + 1] =
                         (apiStack_183c + (uint)bVar17 * -2 + (uint)bVar17 * -2 + 0x5f9)
                         [(uint)bVar17 * -2 + 1];
                    local_48 = (int **)&local_28;
                    local_4c = (int **)0x5617c8;
                    FUN_0055abd8(3,local_24,&DAT_0056245c);
                    local_48 = (int **)0x5617da;
                    uVar4 = FUN_0055d480(1,local_28,&DAT_0056247c);
                    *(undefined2 *)(iVar11 + 0x1c) = uVar4;
                    if (*(short *)(iVar11 + 0x1c) < 1) {
                      *(undefined2 *)(iVar11 + 0x1c) = 1;
                    }
                    local_48 = (int **)0x5617fd;
                    uVar4 = FUN_0055d480(2,local_28,&DAT_0056247c);
                    *(undefined2 *)(iVar11 + 0x1e) = uVar4;
                    if (*(short *)(iVar11 + 0x1e) < 0) {
                      *(undefined2 *)(iVar11 + 0x1e) = 0;
                    }
                    local_48 = (int **)&local_2c;
                    local_4c = (int **)0x561824;
                    FUN_0055abd8(3,local_28,&DAT_0056247c);
                    if (local_2c == (undefined1 *)0x0) {
                      *(undefined2 *)(iVar11 + 0x20) = 0;
                    }
                    else {
                      local_48 = (int **)0x561832;
                      uVar4 = FUN_0040d214(local_2c);
                      *(undefined2 *)(iVar11 + 0x20) = uVar4;
                      if (*(short *)(iVar11 + 0x20) < 0) {
                        *(undefined2 *)(iVar11 + 0x20) = 0;
                      }
                    }
                    local_48 = (int **)&local_2c;
                    local_4c = (int **)0x561861;
                    FUN_0055abd8(4,local_28,&DAT_0056247c);
                    if (local_2c == (undefined1 *)0x0) {
                      *(undefined2 *)(iVar11 + 0x22) = 1;
                    }
                    else {
                      local_48 = (int **)0x56186f;
                      uVar4 = FUN_0040d214(local_2c);
                      *(undefined2 *)(iVar11 + 0x22) = uVar4;
                    }
                    if ((int)*(short *)(iVar11 + 0x2c) + (int)*(short *)(iVar11 + 0x2e) +
                        (int)*(short *)(iVar11 + 0x30) + (int)*(short *)(iVar11 + 0x32) == 0) {
                      if (*(short *)(iVar11 + 0x20) == 0) {
                        local_48 = (int **)0x5618da;
                        uVar4 = FUN_004b5f40(local_8[0x1e23] + -0x38 + (int)local_20 * 0x38);
                        *(undefined2 *)(iVar11 + 0x2c) = uVar4;
                        local_48 = (int **)0x5618fa;
                        uVar4 = FUN_004b5f78(local_8[0x1e23] + -0x38 + (int)local_20 * 0x38);
                        *(undefined2 *)(iVar11 + 0x2e) = uVar4;
                        *(undefined2 *)(iVar11 + 0x30) = *(undefined2 *)(iVar11 + 0x2c);
                        *(undefined2 *)(iVar11 + 0x32) = *(undefined2 *)(iVar11 + 0x2e);
                      }
                      else {
                        *(undefined2 *)(iVar11 + 0x2c) = *(undefined2 *)(iVar11 + 0x20);
                        *(undefined2 *)(iVar11 + 0x2e) = *(undefined2 *)(iVar11 + 0x20);
                        *(undefined2 *)(iVar11 + 0x30) = *(undefined2 *)(iVar11 + 0x20);
                        *(undefined2 *)(iVar11 + 0x32) = *(undefined2 *)(iVar11 + 0x20);
                      }
                    }
                    local_48 = (int **)0x56192d;
                    uVar7 = FUN_0055d570(local_8,local_8[0x1e23] + -0x38 + (int)local_20 * 0x38);
                    *(undefined4 *)(iVar11 + 0x34) = uVar7;
                  }
                }
              }
            }
          }
LAB_00561ca4:
          iVar6 = iVar6 + 1;
          local_3c = (int **)((int)local_3c + -1);
          uVar15 = local_3c == (int **)0x0;
        } while (!(bool)uVar15);
      }
      iVar18 = iVar18 + 1;
      local_38 = (undefined1 **)((int)local_38 + -1);
    } while (local_38 != (undefined1 **)0x0);
  }
  ppiVar2 = local_3c;
  *in_FS_OFFSET = (int)local_44;
  local_3c = (int **)0x561cf2;
  if (piVar8 != (int *)0x0) {
    local_40 = (int *)0x561cd7;
    FUN_00414340(apiStack_183c + 0x60a,local_44,ppiVar2);
  }
  if (local_10 != (int *)0x0) {
    local_40 = (int *)0x561ce5;
    FUN_00414340(&local_10);
  }
  return;
}

