function show_ppm(ppm_path, save_png_path)
    if nargin < 1, ppm_path = 'sobel_out.ppm'; end
    fid = fopen(ppm_path, 'r');
    assert(fid>0, 'Cannot open %s', ppm_path);
    magic = fscanf(fid, '%2c', 1);
    assert(any(strcmp(magic, {'P6','P5'})), 'Unsupported magic: %s', magic);
    c = fread(fid, 1, 'uint8');
    function tok = next_token()
        tok = '';
        while true
            ch = fread(fid, 1, 'uint8=>char');
            if isempty(ch); break; end
            if ch=='#'
                while true
                    ch2 = fread(fid, 1, 'uint8=>char');
                    if isempty(ch2) || ch2==10 || ch2==13, break; end
                end
                continue;
            end
            if isspace(ch)
                if ~isempty(tok), return; end
                continue;
            else
                tok = [tok ch];
            end
        end
    end
    w = str2double(next_token());
    h = str2double(next_token());
    maxv = str2double(next_token());
    assert(maxv==255, 'Only 8-bit images supported');
    fseek(fid, 1, 0);
    if strcmp(magic,'P6')
        raw = fread(fid, w*h*3, 'uint8=>uint8');
        fclose(fid);
        img = reshape(raw, [3, w, h]);
        img = permute(img, [3,2,1]);
    else % P5
        raw = fread(fid, w*h, 'uint8=>uint8');
        fclose(fid);
        gray = reshape(raw, [w, h])';
        img = repmat(gray, [1 1 3]);
    end
    image(img); axis image off; title(sprintf('%s (%dx%d)', ppm_path, w, h));
    drawnow;
    if nargin >= 2 && ~isempty(save_png_path)
        imwrite(img, save_png_path);
        fprintf('Saved %s\n', save_png_path);
    end
end
